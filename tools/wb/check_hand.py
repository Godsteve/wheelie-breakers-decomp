"""Check every file in src_hand (or the ones named, or --from FOLDER to test other versions and take over those that are exact)."""
import sys,os,glob,io,contextlib,shutil,importlib
sys.path[:0]=['tools/wb'];from concurrent.futures import ProcessPoolExecutor
def one(a):
    ad,src,save=a;T=importlib.import_module('try');p=f'{T.W}/{ad}.c'
    if os.path.abspath(src)!=os.path.abspath(p): shutil.copy(src,p)
    o=io.StringIO()
    with contextlib.redirect_stdout(o): v=T.attempt(ad,True,save)
    return ad,v,o.getvalue().strip()[-300:]
def whole(p):
    """a file of src_hand/units: every function of its range"""
    import re,match as M,draft as D,strict as X
    s=open(p,encoding='utf8').read();a,b=(int(x,16) for x in re.search(r'wb-unit: (\w{8}) (\w{8})',s).groups());q=p
    if 'wb-raw' not in s: q=f'build/work/_u{os.getpid()}.c';open(q,'w',encoding='utf8').write(f'#include "wb/{D.region(a)}.h"\n'+s)
    elif 'wb-name' in s:                                                     # the compiler has to see another file name
        d=f'build/work/_u{os.getpid()}';os.makedirs(d,exist_ok=True);q=d+'/'+re.search(r'wb-name: (\S+)',s)[1];open(q,'w',encoding='utf8').write(s)
    F,e=M.comp(q,D.cc(s),D.flags(s));L=[(v[0],k,v[1]) for k,v in M.syms().items() if v[1] and a<=v[0]<=b]
    if q!=p: os.remove(q)
    return p,len(L),[f'{x:08X} {n}' for x,n,z in L if not F or n not in F or M.cmpf(*F[n],x,z)[0]]
if __name__=='__main__':
    A=sys.argv[1:];d='src_hand'
    if A[:1]==['--from']: d=A[1];A=A[2:]
    L=[(os.path.basename(p)[:8],p,d!='src_hand') for p in sorted(glob.glob(d+'/8*.c')) if not A or os.path.basename(p)[:8] in A]
    with ProcessPoolExecutor(10) as ex: R=list(ex.map(one,L,chunksize=8))
    print(d,'files',len(R),'exact',sum(r[1]==100 for r in R));[print(r) for r in R if r[1]!=100][:0]
    for r in R:
        if r[1]!=100: print(' ',r[0],r[2])
    if d=='src_hand' and not A:
        for p in sorted(glob.glob('src_hand/units/*')): print('whole file %s: %d functions, not exact: %s'%whole(p))
