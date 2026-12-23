import sys,os,glob,subprocess,shlex,collections,re,json,time
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'tools/wb');import match as M
K='build/wii_ipl'
def inc(bte): return ' '.join('-i '+x for x in 'include include/global libs/MetroTRK/include libs/Runtime/include libs/MSL/include libs/RVL_SDK/include libs/RevoEX/include libs/NW4R/include libs/RVLMiddleware/TMC_JPEG/include libs/RVLFaceLib/include libs/EGG/include'.split())+f' -ir {bte} -i {bte}'
B='-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse -D_REVOLUTION -DBUILD_VERSION=0 -DVERSION_43U -DNDEBUG=1 -DTARGET_RVL -W off -c '
RT='-use_lmw_stmw on -str reuse,pool,readonly -fp_contract off -gccinc -D_IEEE_LIBM'
def fl(s):
    if '/Runtime/' in s: return RT
    if '/MSL/' in s: return '-ipa file -str reuse,pool,readonly -fp_contract off -use_lmw_stmw on'
    if '/MetroTRK/' in s: return RT+' -inline deferred -sdata 0'
    return '-ipa file -fp_contract off -enc SJIS'
V={'ipl':'-DSDK_IPL','plain':'','ipl noenc':'-DSDK_IPL','plain exc':'-Cpp_exceptions on','plain contract':'-fp_contract on','plain noipa':'-ipa off'}
BTE='libs/RVL_SDK/include/private/bte'
def comp(a):
    s,v=a;o=os.path.abspath('build/work/i_'+re.sub(r'\W','_',s+v)+'.o');mw='GC/2.7' if '/MetroTRK/' in s else 'GC/3.0a5.2'
    r=subprocess.run([os.path.abspath(f'build/compilers/{mw}/mwcceppc.exe'),*shlex.split(B+inc(BTE)+' '+fl(s)+' '+V[v]),'-o',o,s],cwd=K,capture_output=True,text=True,errors='replace')
    if not os.path.exists(o): return s,v,None,' '.join((r.stdout+r.stderr).split())[:330]
    F=M.elf(o);os.remove(o);return s,v,F,''
S=sorted(os.path.relpath(p,K).replace('\\','/') for e in('c','cpp') for p in glob.glob(f'{K}/libs/**/*.{e}',recursive=True));S=[s for s in S if not re.search('eZiText|Opera|/net/|/vf/|gamespy',s)]
if __name__=='__main__':
    t=time.time();vs=sys.argv[1:] or ['plain'];print('bte',BTE)
    with ThreadPoolExecutor(6) as ex: C=list(ex.map(comp,[(s,v) for s in S for v in vs]))
    Z=collections.defaultdict(list);Y=M.syms()
    for n,(a,z) in Y.items():
        if z and M.rd(a,4) and 0x80124C00<=a<0x802433AC: Z[z].append(a)
    r=json.load(open('build/RYOEA4/report.json'));ok={int(f.get('metadata',{}).get('virtual_address') or Y.get(f['name'],(0,))[0]) for u in r['units'] for f in u.get('functions',[]) if f.get('fuzzy_match_percent')==100}
    for v in vs:
        u={};nn=0;out=[]
        for s,w,F,e in C:
            if w!=v: continue
            for i,(n,(c,rr)) in enumerate((F or {}).items()):
                nn+=1;h=[a for a in Z.get(len(c),[]) if not M.cmpf(c,rr,a,len(c))[0]];out.append(dict(file='ipl/'+s,i=i,name=n,size=len(c),hits=['%08X'%a for a in h],rel={str(o):[x[0],x[1],x[2]] for o,x in rr.items()}))
                if len(h)==1: u[h[0]]=len(c)
        json.dump(out,open(f'build/work/ipl_lm_{v.replace(" ","_")}.json','w'));new=[a for a in u if a not in ok]
        print(v,'files',len(S),'failed',sum(c[2] is None for c in C if c[1]==v),'functions',nn,'one place',len(u),'new',len(new),'bytes',sum(u[a] for a in new))
    E=collections.Counter();X={}
    for c in C:
        if c[2] is None and c[1]==vs[0]: m=re.search(r'Error: \^* ?# (.{0,90})',c[3]);k=m[1][:70] if m else c[3][:100];E[k]+=1;X[k]=c[0]
    [print(n,k,'|',X[k]) for k,n in E.most_common(10)];print('seconds',round(time.time()-t))
