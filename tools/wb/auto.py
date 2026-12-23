"""Try automatic rewrites and other compiler settings on functions that do not match yet. A strict match is saved to src_hand/ADDR.c
usage: python tools/wb/auto.py flags N        compare settings on N functions
       python tools/wb/auto.py fix [region ...]"""
import sys,os,re,json,random,collections,itertools,time
sys.path[:0]=['tools/wb'];import match as M,draft as D,strict as T
from concurrent.futures import ProcessPoolExecutor
SC={x[0]:x for x in json.load(open('build/work/score.json'))}
def ptrfix(s):
    ty={m[2]:m[1] for m in re.finditer(r'^\s+([A-Z]\w*(?: \*)*) \*(\w+);$',s,re.M)}|{m[2]:m[1] for m in re.finditer(r'[(,]\s*([A-Z]\w*) \*(\w+)(?=[,)])',s)}|{m[2]:m[1] for m in re.finditer(r'^\s+((?:s|u|f)(?:8|16|32|64)(?: \*)*) \*(\w+);$',s,re.M)}|{m[1]:'void' for m in re.finditer(r'^\s+void \*\*(\w+);$',s,re.M) if 0}
    def f(m):
        v=m[2]
        return f'{m[1]}{v} = ({ty[v]} *)((s8 *){v} {m[3]} {m[4]});' if v in ty else m[0]
    s=re.sub(r'^(\s+)(\w+) ([+-])= (0x[0-9A-F]+|\d+|[\w ()*&]+);$',f,s,flags=re.M)
    return re.sub(r'^(\s+)(\w+) = (\w+) ([+-]) (0x[0-9A-F]+|\d+);$',lambda m:f'{m[1]}{m[2]} = ({ty[m[2]] if m[2] in ty else "void"} *)((s8 *){m[3]} {m[4]} {m[5]});' if m[3] in ty else m[0],s,flags=re.M)
def forfix(s):
    # i = 0; do { ... i += 1; } while (i < N)   ->  for
    def f(m):
        ind,v,body,lim=m[1],m[2],m[3],m[4]
        b=re.sub(r'^\s+%s \+= 1;\n'%v,'',body,count=1,flags=re.M)
        return f'{ind}for ({v} = 0; {v} < {lim}; {v}++) {{\n{b}{ind}}}\n' if b!=body else m[0]
    return re.sub(r'^( +)(\w+) = 0;\n(?:\1\w+ = [^\n]+;\n)?\1do \{\n((?:.*\n)*?)\1\} while \(\2 < (\w+)\);\n',f,s,flags=re.M)
def nocast(s): return re.sub(r'\((?:s32|u32)\) (?=[\w\->\.\[\]]+ [=!]= )','',s)
def retfix(s): return re.sub(r'^    if \((.+)\) \{\n        return;\n    \}\n',lambda m:m[0],s)
def bools(s): return re.sub(r'= \(u8\) |= \(s8\) |= \(s16\) |= \(u16\) ','= ',s)
def tern(s): return re.sub(r'^( +)(\w+) = (\w+);\n\1if \((.+)\) \{\n\s+\2 = (\w+);\n\1\}\n',r'\1\2 = (\4) ? \5 : \3;\n',s,flags=re.M)
def swapdecl(s):
    m=re.search(r'\{\n((?: {4}[\w \*]+;\n){2,})',s)
    return s.replace(m[1],''.join(reversed(m[1].splitlines(True))),1) if m else s
def inl(s):
    # use a temporary only once -> put it in place
    for m in list(re.finditer(r'^( +)(temp_\w+) = ([^;\n]+);\n',s,re.M)):
        v=m[2]
        if len(re.findall(r'\b%s\b'%v,s))==3: 
            a=s[:m.start()]+s[m.end():];s=re.sub(r'\b%s\b(?!;)'%v,lambda q:'('+m[3]+')',a,count=2) if 0 else s
    return s
FIX=[ptrfix,forfix,nocast,bools,tern,swapdecl]
def head(s,n,k,g):
    if k!='typed': return '#include "types.h"\n#include "m2c_macros.h"\n'
    return f'#include "wb/{g}.h"\n'+'\n'.join(D.CTX[g][c] for c in set(re.findall(r'\b([A-Za-z_]\w*)\(',s)) if c in D.CTX[g] and c!=n)+'\n'
def test(ad,n,z,s,h,fl,S,strict=True):
    p=f'build/work/_a_{os.getpid()}.c';open(p,'w',encoding='utf8').write(h+s);o=p[:-2]+'.o'
    import subprocess,shlex
    r=subprocess.run([os.path.abspath('build/compilers/GC/3.0a5.2/mwcceppc.exe'),*shlex.split(fl),'-o',o,p],capture_output=True)
    if not os.path.exists(o): return 0
    F=M.elf(o);sec=T.sections(o);os.remove(o)
    if n not in F: return 0
    c,R=F[n];bad,k=M.cmpf(c,R,int(ad,16),z)
    if bad: return 99.0*(k-len(bad))/k
    return 100 if not T.wrong(c,R,int(ad,16),S,sec) else 99.5
def fix(ads):
    S=T.names();out=[]
    for ad in ads:
        _,n,z,g,p0,_,_=SC[ad];best=(-1,'');done=set()
        for k,O in(('typed',D.O2),('plain',D.O1)):
            q=f'{O}/{ad}.c'
            if not os.path.exists(q): continue
            s0=open(q,encoding='utf8').read()
            if 'Decompilation failure' in s0 or 'M2C_ERROR' in s0: continue
            C=[('',s0)]
            for r in range(1,4):
                for c in itertools.combinations(FIX,r):
                    s=s0
                    for f in c: s=f(s)
                    C.append(('+'.join(f.__name__ for f in c),s))
            for nm,s in C:
                if (k,s) in done or (nm=='' and p0>0 and p0!=100 and 0): continue
                done.add((k,s));v=test(ad,n,z,s,head(s,n,k,g),D.FL,S)
                if v>best[0]: best=(v,k+' '+nm)
                if v==100:
                    h='' if k=='typed' else ''
                    open(f'src_hand/{ad}.c','w',encoding='utf8').write(re.sub(r'[ \t]*/\* (extern|static) \*/','',s));break
            if best[0]==100: break
        out.append((ad,n)+best)
    return out
def flags(a):
    ads,fl=a;S=T.names();return [test(ad,SC[ad][1],SC[ad][2],s:=open((D.O2 if SC[ad][5]=='typed' else D.O1)+f'/{ad}.c',encoding='utf8').read(),head(s,SC[ad][1],SC[ad][5],SC[ad][3]),fl,S) for ad in ads]
if __name__=='__main__':
    t=time.time()
    if sys.argv[1]=='flags':
        random.seed(1);near=[a for a,x in SC.items() if x[3] in('engine','race1','race2','story','menu') and 70<=x[4]<100 and x[2]>=60];ex=[a for a,x in SC.items() if x[3] in('engine','race1','race2','story','menu') and x[4]==100 and x[2]>=64]
        N=int(sys.argv[2]);A=random.sample(near,min(N,len(near)))+random.sample(ex,min(N//3,len(ex)));V={'now':D.FL,'inline auto':D.FL.replace('-inline off','-inline auto'),'O4,s':D.FL.replace('-O4,p','-O4,s'),'O3,p':D.FL.replace('-O4,p','-O3,p'),'O2,p':D.FL.replace('-O4,p','-O2,p'),'no lmw':D.FL.replace('-use_lmw_stmw on ',''),'ipa file':D.FL+' -ipa file','contract off':D.FL.replace('-fp_contract on','-fp_contract off'),'cpp off':D.FL.replace('-Cpp_exceptions on','-Cpp_exceptions off'),'c++':D.FL}
        V.pop('c++')
        with ProcessPoolExecutor(12,initializer=D.load) as ex2: R=dict(zip(V,ex2.map(flags,[(A,f) for f in V.values()])))
        for k,r in R.items(): print('%-13s'%k,'average %.2f'%(sum(r)/len(r)),'exact',sum(v==100 for v in r),'better than now',sum(v>b+.01 for v,b in zip(r,R['now'])),'worse',sum(v<b-.01 for v,b in zip(r,R['now'])))
    else:
        only=sys.argv[2:];ads=[a for a,x in SC.items() if (x[3] in only or not only) and x[4]<100 and x[5] and x[2]<=1200 and not os.path.exists(f'src_hand/{a}.c')];ads.sort(key=lambda a:-SC[a][4])
        ads=[a for a in ads if SC[a][4]>=float(os.environ.get('MIN','60'))]
        with ProcessPoolExecutor(12,initializer=D.load) as ex2: R=[y for x in ex2.map(fix,[ads[i::60] for i in range(60)]) for y in x]
        print(only,'tried',len(R),'new exact',sum(r[2]==100 for r in R),collections.Counter(r[3] for r in R if r[2]==100).most_common(12));json.dump(R,open('build/work/auto_'+'_'.join(only)+'.json','w'))
    print('seconds',round(time.time()-t))
