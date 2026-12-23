"""Search over ways to declare the local variables of near misses until one matches (order, initialiser, const, one counter per loop).
usage: python tools/wb/permute.py REGION[,REGION] | ADDR[,ADDR] [MINPERCENT] [SECONDS each] [PROCESSES]     exact ones are saved to src_hand/ADDR.c"""
import sys,os,re,json,random,time,io,contextlib,importlib,collections
sys.path[:0]=['tools/wb'];from concurrent.futures import ProcessPoolExecutor
TY=r'(?:const )?(?:struct )?(?:s32|u32|s16|u16|s8|u8|f32|f64|void|char|M2C_UNK|[A-Z]\w*)'
def variants(s0,n):
    """the text itself, plus: a pointer parameter const, own counter per loop"""
    yield s0
    t=re.sub(r'\b(\w+) \+= 1;',r'\1++;',s0)
    if t!=s0: yield t
def work(a):
    ad,src,sec=a;T=importlib.import_module('try');A=T.D;S=T.T.names();n=next((k for k,v in S.items() if v[0]==int(ad,16) and v[1]),None)
    s0=re.sub(r'[ \t]*/\* (extern|static) \*/','',open(src,encoding='utf8').read());p=f'{T.W}/{ad}.c';keep=open(p,encoding='utf8').read() if os.path.exists(p) else None;random.seed(int(ad,16))
    def score(s):
        open(p,'w',encoding='utf8').write(s);o=io.StringIO()
        with contextlib.redirect_stdout(o): r=T.attempt(ad,True,True)
        m=re.search(r'similarity ([\d.]+)',o.getvalue());return (r,float(m[1])) if m else (r,100.0 if r>=99 else 0)
    best=(-1,0);bs=s0;t0=time.time();cnt=0
    try:
        for base in variants(s0,n):
            m=re.search(r'^[^\n;]*\b%s\([^;\n]*\)\s*\{\n'%re.escape(n),base,re.M)
            if not m: break
            head,L=base[:m.end()],base[m.end():].split('\n');D=[]
            for i,l in enumerate(L):
                q=re.match(r'^( +)(%s) (\**)(const )?(\w+)(?: = (.*))?;$'%TY,l)
                if q and not (q[6] or '').startswith('{'): D.append(dict(ind=q[1],t=q[2].replace('const ','') if '*' not in q[3] else q[2],st=q[3],n=q[5],e=q[6],i=i,mode='init' if q[6] else 'decl'))
            if len({d['n'] for d in D})!=len(D): break
            # first assignments at function level can become initialisers
            def build(mode,order,ins0):
                out=list(L);top=[]
                for d,md in zip(D,mode):
                    c=d['st']+('const ' if d['st'] and md=='const' else '');t=('const ' if not d['st'] and md=='const' else '')+d['t']
                    if d['e'] is not None and md!='split': out[d['i']]=f"{d['ind']}{t} {c}{d['n']} = {d['e']};"
                    elif d['e'] is not None: out[d['i']]=f"@A{d['ind']}{d['n']} = {d['e']};";top.append(d)
                    else: out[d['i']]=None;top.append(d)
                k=sorted(top,key=lambda d:order[D.index(d)]);lines=[x for x in out if x is not None]
                res=lines[:0]+[f"    {d['t']} {d['st']}{d['n']};" for d in k]+lines;r2=[];pend=[]
                for x in res:
                    if x.startswith('@A'): pend.append(x[2:]);continue
                    if pend and x.strip() and not re.match(r'^ +%s \**(?:const )?\w+(?: = .*|\[.*)?;$'%TY,x): r2+=pend;pend=[]
                    r2.append(x)
                return head+'\n'.join(r2+pend)
            z=score(base);cnt+=1
            if z>best: best,bs=z,base
            if best[0]==100: break
            if z[0]<=0 or not D: continue
            st=([d['mode'] for d in D],list(range(len(D))));cur=(z,st);seen={base};N=0;t=time.time()
            while time.time()-t<sec and best[0]<100 and N<400:
                mo,o=list(cur[1][0]),list(cur[1][1])
                for _ in range(random.choice((1,1,1,2,3))):
                    c=[i for i,d in enumerate(D) if d['e'] is not None]
                    if random.random()<.4 and c: mo[random.choice(c)]=random.choice(('init','const','split'))
                    elif len(D)>1:
                        i,j=random.sample(range(len(D)),2)
                        if random.random()<.5: o[i],o[j]=o[j],o[i]
                        else: x=sorted(range(len(D)),key=lambda q:o[q]);x.insert(random.randrange(len(D)),x.pop(random.randrange(len(D))));o=[x.index(q) for q in range(len(D))]
                s=build(mo,o,0)
                if s in seen: N+=1;continue
                seen.add(s);z=score(s);cnt+=1
                if z>best: best,bs=z,s
                if z>=cur[0] or random.random()<.04: cur=(z,(mo,o))
            if best[0]==100: break
    finally: open(p,'w',encoding='utf8').write(bs if best[0]>0 else (keep or s0))
    return ad,n,best,cnt
if __name__=='__main__':
    R=sys.argv[1].split(',');lo=float((sys.argv+['85'])[2]) if len(sys.argv)>2 else 85;sec=float(sys.argv[3]) if len(sys.argv)>3 else 25;pr=int(sys.argv[4]) if len(sys.argv)>4 else 8
    sys.argv=['x','x'];T=importlib.import_module('try');D=T.D;L=[]
    for ad,x in T.SC.items():
        if (x[3] not in R and ad not in R) or x[4]==100 or os.path.exists(f'src_hand/{ad}.c'): continue
        src=f'{T.W}/{ad}.c' if os.path.exists(f'{T.W}/{ad}.c') else (D.O2 if x[5]!='plain' else D.O1)+f'/{ad}.c'
        if os.path.exists(src) and (x[4]>=lo or src.startswith(T.W) or ad in R): L.append((ad,src,sec))
    t=time.time();L.sort();
    with ProcessPoolExecutor(pr) as ex: Q=list(ex.map(work,L))
    print(R,'tried',len(Q),'exact',sum(q[2][0]==100 for q in Q),'variants',sum(q[3] for q in Q),'seconds',round(time.time()-t));json.dump(Q,open('build/work/permute_'+'_'.join(R)+'.json','w'))
    for q in sorted(Q,key=lambda q:-q[2][0]): print(' ',q[0],q[1],'%.1f %.1f'%q[2],q[3])
