"""Compile the library files of another public project with our compiler and look for functions that are still open in the game.
usage: python tools/wb/test_ext.py petari|mkw [VARIANT ...]      out: build/work/ext_PROJECT.json"""
import sys,os,glob,subprocess,shlex,collections,re,json,time
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'tools/wb');import match as M
P=sys.argv[1];K='libs/'+P;TMP=os.path.abspath('build/work/ext_tmp');os.makedirs(TMP,exist_ok=True)
B='-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -maxerrors 1 -nosyspath -RTTI off -str reuse -enc SJIS -W off -c -DNDEBUG=1 '
if P=='petari':
    vers=re.search(r'VERSIONS = \[(.*?)\]',open(K+'/configure.py',encoding='utf8').read(),re.S)[1];vers=re.findall(r'"(\w+)"',vers);n=vers.index('RMGE01') if 'RMGE01' in vers else 0
    I='-i include -i libs/MSL_C++/include -i libs/MSL_C/include -i libs/MetroTRK/include -i libs/RVLFaceLib/include -i libs/RVL_SDK/include -i libs/Runtime/include -i libs/nw4r/include -i src/RVL_SDK/bte -ir libs/MSL_C/include -ir libs/MSL_C++/include -ir libs/RVL_SDK/include/revolution/bte -DREVOLUTION '+f'-d VERSION={n} '+' '.join(f'-d {v}={i}' for i,v in enumerate(vers))
    S=[p for d in('RVL_SDK','nw4r','MSL_C','Runtime','MetroTRK','RVLFaceLib') for e in('c','cpp') for p in glob.glob(f'{K}/src/{d}/**/*.{e}',recursive=True)]
else:
    B=B.replace('-nosyspath','-gccinc -nostdinc');I='-i include -i src -i lib/MSL/include -i lib/MSL/src -i lib -DREVOKART -func_align 4'
    S=[p for e in('c','cpp') for p in glob.glob(f'{K}/lib/**/*.{e}',recursive=True) if 'gamespy' not in p]
S=sorted(os.path.relpath(p,K).replace('\\','/') for p in S)
RT='-use_lmw_stmw on -str reuse,pool,readonly -fp_contract off -gccinc -common off'
def lib(s):
    if re.search('Runtime|/runtime/',s): return RT+' -ipa off'
    if 'TRK' in s: return RT+' -inline deferred,auto -sdata 0 -sdata2 0'
    if 'MSL' in s: return '-str reuse,pool,readonly -use_lmw_stmw on'
    return ''
V={'ipa':'-ipa file -fp_contract off','ipa contract':'-ipa file -fp_contract on','plain':'-fp_contract off','exc':'-ipa file -fp_contract off -Cpp_exceptions on','size':'-ipa file -O4,s','c99':'-ipa file -lang=c99','s52':'-ipa file','s50':'-ipa file','w10':'-ipa file','w10 exc':'-ipa file -cpp_exceptions on','s50 exc':'-ipa file -cpp_exceptions on','s52 exc':'-ipa file -cpp_exceptions on','s52 contract':'-ipa file -fp_contract on'}
MW={'s50 exc':'GC/3.0a5','s50':'GC/3.0a5','w10':'Wii/1.0','w10 exc':'Wii/1.0'}
def comp(a):
    s,v=a;o=TMP+'/'+re.sub(r'\W','_',s+v)+'.o'
    if v=='c99' and not s.endswith('.c'): return s,v,None,'c99 skipped'
    mw='GC/2.7' if 'TRK' in s else MW.get(v,'GC/3.0a5.2')
    try: r=subprocess.run([os.path.abspath('build/tools/sjiswrap.exe'),os.path.abspath(f'build/compilers/{mw}/mwcceppc.exe'),*shlex.split((B.replace('-enc SJIS','') if mw=='GC/2.7' else B)+I+' -i '+os.path.dirname(s)+' '+(V[v].replace('-ipa file','') if mw=='GC/2.7' else V[v])+' '+lib(s)),'-o',o,s],cwd=K,capture_output=True,text=True,errors='replace',timeout=40)
    except subprocess.TimeoutExpired: return s,v,None,'timeout'
    if not os.path.exists(o): return s,v,None,' '.join((r.stdout+r.stderr).split())[:330]
    F=M.elf(o);os.remove(o);return s,v,F,''
def asmset(s):                       # names whose body is assembly in the source
    t=open(f'{K}/{s}',encoding='utf8',errors='replace').read()
    A=set(re.findall(r'\basm\b[^;{}()=]*?([\w~]+)\s*\([^;{}]*\)\s*(?:const\s*)?\{',t))
    for m in re.finditer(r'([\w~]+)\s*\([^;{}]*\)\s*(?:const\s*)?\{',t):
        if re.match(r'[^{}]*\b(asm|__asm__)\b[^{}]*\{?[^}]*\bnofralloc',t[m.end():m.end()+400]): A.add(m[1])
    return A
if __name__=='__main__':
    t=time.time();vs=sys.argv[2:] or ['ipa','ipa contract','plain','exc']
    with ThreadPoolExecutor(5) as ex: C=list(ex.map(comp,[(s,v) for s in S for v in vs]))
    Y=M.syms();Z=collections.defaultdict(list)
    for n,(a,z) in Y.items():
        if z and M.rd(a,4) and 0x80124C00<=a<0x802433AC: Z[z].append(a)
    r=json.load(open('build/RYOEA4/report.json'));ok={int(f.get('metadata',{}).get('virtual_address') or Y.get(f['name'],(0,))[0]) for u in r['units'] for f in u.get('functions',[]) if f.get('fuzzy_match_percent')==100}
    out={};al=set()
    for s,v,F,e in C:
        A=asmset(s) if F else ()
        for i,(n,(c,rr)) in enumerate((F or {}).items()):
            h=[a for a in Z.get(len(c),[]) if not M.cmpf(c,rr,a,len(c))[0]]
            if len(h)==1: al.add(h[0])
            if h: out.setdefault((s,v),[]).append(dict(i=i,name=n,size=len(c),hits=['%08X'%a for a in h],open=['%08X'%a for a in h if a not in ok],asm=n.split('__')[0] in A or n in A,rel={str(o):[x[0],x[1],x[2]] for o,x in rr.items()}))
    json.dump([dict(file=f'{P}/{s}',variant=v,f=q) for (s,v),q in out.items()],open(f'build/work/ext_{P}.json','w'))
    for v in vs:
        X=[c for c in C if c[1]==v];u={};am=set()
        for (s,w),q in out.items():
            if w==v:
                for x in q:
                    if len(x['hits'])==1 and x['open']: (am.add(x['open'][0]) if x['asm'] else u.__setitem__(x['open'][0],x['size']))
        print(P,v,'files',len(X),'failed',sum(c[2] is None for c in X),'functions',sum(len(c[2] or ()) for c in X),'open+unique',len(u),'bytes',sum(u.values()),'asm-bodied',len(am))
    print('all unique hits',len(al),'known-good among them',len(al&ok))
    E=collections.Counter();X={}
    for c in C:
        if c[2] is None and c[1]==vs[0]: m=re.search(r'Error: \^* ?# (.{0,90})',c[3]);k=(m[1] if m else c[3])[-95:];E[k]+=1;X[k]=c[0]
    [print(n,k,'|',X[k]) for k,n in E.most_common(9)];print('seconds',round(time.time()-t))
