"""Open library functions whose name exists in one of the library sources: how close is that source?
usage: python tools/wb/lib_near.py      out: build/work/lib_near.json  [address, name, size, percent, file, setting]"""
import sys,os,re,json,csv,difflib,subprocess,collections
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'tools/wb');import match as M
P=sys.argv[1:]
if P and P[0]=='one':
    p=P[1];sys.argv=['x',p];import test_ext as T
    Y=M.syms();r=json.load(open('build/RYOEA4/report.json'));ok={int(f.get('metadata',{}).get('virtual_address') or Y.get(f['name'],(0,))[0]) for u in r['units'] for f in u.get('functions',[]) if f.get('fuzzy_match_percent')==100}
    N={};
    for n,(a,z) in Y.items():
        if 0x80124C00<=a<0x802433AC and z and a not in ok: N.setdefault(n.split('@')[0],[]).append((a,z))
    v='ipa';out=[]
    with ThreadPoolExecutor(4) as ex: C=list(ex.map(T.comp,[(s,v) for s in T.S]))
    for s,_,F,e in C:
        for n,(c,R) in (F or {}).items():
            for a,z in N.get(n,[]):
                def w(b,mask): return [M.U(b,i)&(M.MASK.get(next((R[o][0] for o in(i,i+2) if o in R),-1),0xffffffff) if mask else 0xffffffff) for i in range(0,len(b)-3,4)]
                t=M.rd(a,z);A=[x>>16 if x>>26!=18 else 18 for x in w(t,0)];B=[x>>16 if x>>26!=18 else 18 for x in w(c,0)]
                A=[x>>5 if x>31 else x for x in A];B=[x>>5 if x>31 else x for x in B]
                out.append(['%08X'%a,n,z,round(100*difflib.SequenceMatcher(None,A,B,autojunk=False).ratio(),1),f'{p}/{s}',v])
    json.dump(out,open(f'build/work/lib_near_{p}.json','w'))
else:
    Q=[subprocess.Popen([sys.executable,__file__,'one',p]) for p in('petari',)];[q.wait() for q in Q]
    best={}
    for p in('petari',):
        for x in json.load(open(f'build/work/lib_near_{p}.json')):
            if x[0] not in best or x[3]>best[x[0]][3]: best[x[0]]=x
    L=sorted(best.values());json.dump(L,open('build/work/lib_near.json','w'),indent=0)
    H=collections.Counter(int(x[3]//10*10) for x in L);print('open with a named source',len(L),sum(x[2] for x in L),sorted(H.items()))
