"""Compile the Wii Sports decompilation's library sources (build/ogws) and find identical functions in this game.
usage: python tools/wb/libmatch.py [--mw GC/3.0a5.2] [--out FILE.json] [folder prefix ...]"""
import sys,os,re,json,glob,time,shlex,subprocess,collections
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'tools/wb');import match as M
a=sys.argv[1:];g=lambda k,d:a[a.index(k)+1] if k in a else d
VAR=g('--var','');MW=g('--mw','GC/3.0a5.2');OUT=g('--out','build/work/libmatch.json');PRE=[x for x in a if not x.startswith('--') and x not in(MW,OUT,VAR)]
G='build/ogws';R='RSPE01_01'
B=f'''-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse -i include -i include/MSL -i include/MSL/internal -DBUILD_VERSION=1 -DVERSION_{R} -DNW4R_BIG_ENDIAN -ir include/revolution/BTE -DREVOLUTION -DNDEBUG -DNW4R_DISABLE_MAPFILE -DEGG_RELEASE -DRP_PRODUCT -DNW4R_PRODUCT -DNW4R_VERSION=20070608 -W off -c'''
VARS={'':[],'rev0':[('-DBUILD_VERSION=1','-DBUILD_VERSION=0'),('VERSION_RSPE01_01','VERSION_RSPE01_00'),('-DNW4R_PRODUCT','-DNW4R_RELEASE'),('NW4R_VERSION=20070608','NW4R_VERSION=0')],
 'newer':[('NW4R_VERSION=20070608','NW4R_VERSION=20091231')],'release':[('-DNW4R_PRODUCT','-DNW4R_RELEASE')],'oldnw':[('NW4R_VERSION=20070608','NW4R_VERSION=0')],
 'debug':[('-DNDEBUG','-DDEBUG -DNW4R_DEBUG'),('-DNW4R_PRODUCT','')],'exc':[('-Cpp_exceptions off','-Cpp_exceptions on')],'nw4rdebug':[('-DNW4R_PRODUCT','-DNW4R_DEBUG')]}
for x,y in VARS[VAR]: B=B.replace(x,y)
NW='-enc SJIS -fp_contract off -ipa file -i include/nw4r';RT='-use_lmw_stmw on -str reuse,pool,readonly -fp_contract off -D_IEEE_LIBM'
FL=[('nw4r/g3d/g3d_scnrfl','-enc SJIS -fp_contract on -use_lmw_stmw on -inline deferred -i include/nw4r'),('nw4r/',NW),
 ('egg/','-enc SJIS -use_lmw_stmw on -str reuse,pool,readonly -i include/nw4r -ir include/egg -Cpp_exceptions on'),('runtime/',RT),('MSL/',RT),
 ('MetroTRK/','-use_lmw_stmw on -str reuse,pool,readonly -inline deferred -sdata 0'),('revolution/','-enc SJIS -fp_contract off -ipa file'),
 ('RVLFaceLib/','-enc SJIS -fp_contract off -Cpp_exceptions on -ipa file'),('homebuttonMiniLib/','-sdata 0 -sdata2 0 -enc SJIS -lang c++ -fp_contract off -ipa file -i include/nw4r -i include/homeButtonMiniLib')]
def comp(s):
    f=next((v for k,v in FL if s.startswith(k)),None);mw='GC/2.7' if s.startswith('MetroTRK') else MW
    if f is None: return s,None,'skip'
    o=os.path.abspath('build/work/lib_'+VAR+MW.replace('/','_')+'_'+re.sub(r'\W','_',s)+'.o')
    b=B if mw!='GC/2.7' else B.replace('-enc SJIS','')
    try: r=subprocess.run([os.path.abspath(f'build/compilers/{mw}/mwcceppc.exe'),*shlex.split(b+' '+f),'-o',o,'src/'+s],cwd=G,capture_output=True,text=True,errors='replace',timeout=40)
    except subprocess.TimeoutExpired: return s,None,'timeout'
    if not os.path.exists(o): return s,None,' '.join((r.stdout+r.stderr).split())[:200]
    try: F=M.elf(o)
    except Exception as e: F=None;return s,None,'elf '+repr(e)
    finally: os.remove(o)
    return s,F,''
S=sorted(os.path.relpath(p,G+'/src').replace('\\','/') for e in('c','cpp') for p in glob.glob(f'{G}/src/**/*.{e}',recursive=True))
S=[s for s in S if not s.startswith('Pack/') and s!='main.cpp' and (not PRE or any(s.startswith(p) for p in PRE))]
t=time.time()
with ThreadPoolExecutor(10) as ex: C=list(ex.map(comp,S))
SY=M.syms();Z=collections.defaultdict(list)
for n,(ad,z) in SY.items():
    if z and M.rd(ad,4) and (0x80004000<=ad<0x80006400 or 0x80013260<=ad<0x802433AC): Z[z].append((ad,n))
out=[];bad=[]
for s,F,e in C:
    if F is None:
        if e!='skip': bad.append((s,e))
        continue
    for i,(n,(c,r)) in enumerate(F.items()):
        H=[]
        for ad,_ in Z.get(len(c),[]):
            b,k=M.cmpf(c,r,ad,len(c))
            if not b: H.append(ad)
        refs=[]
        out.append(dict(file=s,i=i,name=n,size=len(c),hits=['%08X'%h for h in H],rel={str(o):[x[0],x[1],x[2]] for o,x in r.items()}))
json.dump(out,open(OUT,'w'))
u=[x for x in out if len(x['hits'])==1];print(VAR,MW,'files',len(S),'failed',len(bad),'functions',len(out),'with a match',sum(bool(x['hits']) for x in out),'unique',len(u),'bytes',sum(x['size'] for x in u),'seconds',round(time.time()-t))
D=collections.defaultdict(lambda:[0,0])
for x in out: k='/'.join(x['file'].split('/')[:2]);D[k][0]+=len(x['hits'])==1;D[k][1]+=1
print({k:f'{v[0]}/{v[1]}' for k,v in D.items()})
for s,e in bad[:8]: print('  ',s,e)
