"""Compile one version of a function with many compiler versions and settings and show the best.
usage: python tools/wb/sweep.py ADDR[=FILE] ... [--cc all|GC/3.0a5,Wii/1.0] [--top N]     FILE defaults to build/work/try/ADDR.c"""
import sys,os,re,glob,itertools,subprocess,shlex
sys.path[:0]=['tools/wb'];import match as M,draft as D,strict as T
from concurrent.futures import ThreadPoolExecutor
a=sys.argv[1:];g=lambda k,d:a[a.index(k)+1] if k in a else d
CC=g('--cc','GC/3.0a5.2');N=int(g('--top','4'));CC=[p.replace('\\','/')[16:] for d in('GC','Wii') for p in glob.glob(f'build/compilers/{d}/*')] if CC=='all' else CC.split(',')
OPT=['','-O4,s','-O2,p','-O1,p','-O0','-opt noschedule','-O2,p -opt noschedule','-O1,p -opt noschedule'] if '--quick' in a else ['','-O4,s','-O3,p','-O2,p','-O1,p','-O0','-opt nopeephole','-opt noschedule','-opt nopropagation','-opt noloop','-opt nolifetimes','-opt nostrength','-O2,p -opt noschedule','-O1,p -opt noschedule','-O3,p -opt noschedule']
SET=[' '.join(x).strip() for x in itertools.product(OPT,['','-ipa file'],['','-inline auto','-use_lmw_stmw off','-sdata 0 -sdata2 0','-fp_contract off','-Cpp_exceptions off'])] if '--quick' not in a else [o+x for o in OPT for x in('',' -ipa file',' -ipa file -sdata 0 -sdata2 0',' -use_lmw_stmw off -fp_contract off')]
os.makedirs('build/work/sweep',exist_ok=True)
if __name__=='__main__':
    S=T.names();D.load()
    for q in [x for x in a if re.match(r'^[0-9A-Fa-f]{8}(=|$)',x)]:
        ad,_,f=q.partition('=');ad=ad.upper();n=next(k for k,v in S.items() if v[0]==int(ad,16) and v[1]);z=S[n][1];r=D.region(int(ad,16));s=open(f or f'build/work/try/{ad}.c',encoding='utf8').read()
        hd=f'#include "wb/{r}.h"\n';ca=set(re.findall(r'\b([A-Za-z_]\w*)\s*\(',s));hd+='\n'.join(D.CTX[r][c].strip() for c in sorted(ca) if c in D.CTX[r] and c!=n and not re.search(r'^\s*(?:extern )?[\w \*]+\b%s\s*\([^;{=]*\)\s*;'%c,s,re.M))+'\n#line 1\n'
        p=f'build/work/sweep/{ad}_{os.getpid()}.c';open(p,'w',encoding='utf8').write(hd+s);base=[e for e in D.extra(s)]
        def one(v):
            mw,fl=v;o=f'build/work/sweep/{ad}_{os.getpid()}_{abs(hash(v))}.o'
            try: subprocess.run([os.path.abspath(f'build/compilers/{mw}/mwcceppc.exe'),*shlex.split(D.flags(s)+' '+fl),'-o',o,p],capture_output=True,timeout=40)
            except Exception: return None
            if not os.path.exists(o): return None
            F=M.elf(o);os.remove(o)
            if n not in F: return None
            c,R=F[n];b,k=M.cmpf(c,R,int(ad,16),z);return k-len(b),k,len(c)-z,mw,fl
        with ThreadPoolExecutor(12) as ex: R=[x for x in ex.map(one,itertools.product(CC,SET)) if x]
        os.remove(p);R.sort(key=lambda x:(-x[0],abs(x[2]),len(x[4])));b=next((x for x in R if x[4]=='' and x[3]=='GC/3.0a5.2'),None)
        print(ad,n,'normal',b and b[:3],'| best',*[f'{x[0]}/{x[1]} {x[3]} [{x[4]}]' for x in R[:N]],sep='  ',flush=True)
