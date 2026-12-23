"""Does an open function match when it stands in one file with its real neighbours? usage: python tools/wb/in_file.py ADDR=FILE ... """
import sys,os,re
sys.path[:0]=['tools/wb'];import match as M,draft as D,make_src as B
from concurrent.futures import ProcessPoolExecutor
U=[(f,g,l) for f,g,l in B.units]
def one(q):
    D.load();ad,_,p=q.partition('=');p=p or f'build/work/try/{ad}.c';f,g,l=next(u for u in U if any(r['address']==ad for r in u[2]));i=next(i for i,r in enumerate(l) if r['address']==ad);nm=l[i]['name'];z=B.sz[int(ad,16)];B.HAND[ad]=p;out=[];B.SC.setdefault(ad,[ad,nm,z,g,100,'typed',''])
    for a,b in((i,i+1),(i-1,i+1),(i-3,i+1),(i-8,i+1),(0,i+1),(i-3,i+4),(0,len(l))):
        a=max(a,0);L=l[a:b]
        for fl in('',' -ipa file'):
            off={r['address'] for r in L if r['address']!=ad and re.search('always_inline|inline_depth|wb-cc',open(h,encoding='utf8').read() if os.path.exists(h:=f"src_hand/{r['address']}.c") else '')}
            for k in range(14):
                t,n,_,_=B.unit(f,g,L,off);t=t.replace('always_inline on','always_inline off') if 0 else t;s=f'build/work/sweep/f_{ad}_{os.getpid()}.c';open(s,'w',encoding='utf8').write(t);F,e=M.comp(s,'GC/3.0a5.2',D.FL+fl);os.remove(s)
                if F is not None: break
                ln=int((re.findall(r'^#\s+(\d+):',e,re.M) or [0])[0]);x=next((m[1] for q in reversed(t.split('\n')[:ln]) if (m:=re.match(r'/\* ([0-9A-F]{8}) size',q))),None)
                if x is None or x==ad or x in off:
                    r=[r['address'] for r in L if r['address'] not in off and r['address']!=ad]
                    if not r: break
                    x=r[0]
                off.add(x)
            if F and nm in F: c,R=F[nm];bad,k2=M.cmpf(c,R,int(ad,16),z);out.append(f"{L[0]['address'][-4:]}..{L[-1]['address'][-4:]}({len(L)-len(off)}){'i' if fl else ''}:{k2-len(bad)}/{k2}")
            else: out.append('x')
    return ad+' '+nm+'  '+' '.join(out)
if __name__=='__main__':
    with ProcessPoolExecutor(7) as ex:
        for r in ex.map(one,sys.argv[1:]): print(r,flush=True)
