"""Turn raw library matches into trusted names: unique matches first, then confirmed by calls and by file order.
writes docs/library_matches.json  {address:{name,file,size,how}} and build/work/lib_refs.json (names seen only through references)"""
import sys,json,collections,struct
sys.path.insert(0,'tools/wb');import match as M
IN,OUT,REF=(sys.argv[1:4]+['build/work/lm_a52.json','docs/library_matches.json','build/work/lib_refs.json'][len(sys.argv)-1:])[:3]
J=json.load(open(IN));SDA={13:0x803B9180,2:0x803BA980}
F=collections.defaultdict(list)
for x in J: x['hits']=[int(h,16) for h in x['hits']];F[x['file']].append(x)
SZ={ad:(z,n) for n,(ad,z) in M.syms().items()}
defs={f:{x['name'] for x in v} for f,v in F.items()}
def refs(x,ad):
    H={}
    for o,(t,n,add) in x['rel'].items():
        o=int(o);w=M.U(M.rd(ad+(o&~3),4),0)
        if not n or n[0]=='@' or n.startswith('...'): continue
        if t==10:
            d=w&0x3fffffc;d-=0x4000000 if d&0x2000000 else 0;yield n,ad+(o&~3)+d-add,'call'
        elif t==109:
            r=(w>>16)&31
            if r in SDA: s=w&0xffff;s-=0x10000 if s&0x8000 else 0;yield n,SDA[r]+s-add,'data'
        elif t in(4,6):
            H.setdefault((n,add),{})[t]=w&0xffff
    for (n,add),h in H.items():
        if 4 in h and 6 in h: yield n,(h[6]<<16)+(h[4]-0x10000 if h[4]&0x8000 else h[4])-add,'data'
A={}      # id(x)->(addr,how)
def votes():
    V=collections.defaultdict(collections.Counter)
    for x in J:
        if id(x) in A:
            for n,t,k in refs(x,A[id(x)][0]): V[(x['file'] if n in defs[x['file']] else '',n)][t]+=1
    return V
for x in J:
    if len(x['hits'])==1 and x['size']>=0x28: A[id(x)]=(x['hits'][0],'unique')
for rnd in range(6):
    n0=len(A);V=votes()
    for x in J:                                             # called from an accepted function at exactly this address
        if id(x) in A or not x['hits']: continue
        c=(V.get((x['file'],x['name'])) or collections.Counter())+(V.get(('',x['name'])) or collections.Counter())
        h=[a for a,_ in c.most_common() if a in x['hits']]
        if h and c[h[0]]>sum(c.values())*.6: A[id(x)]=(h[0],'called')
    for f,v in F.items():                                   # directly next to an accepted neighbour of the same file
        for s in(1,-1):
            for i,x in enumerate(v):
                k=i+s
                if id(x) in A or not(0<=k<len(v)) or id(v[k]) not in A: continue
                y=v[k];ya=A[id(y)][0]
                for h in x['hits']:
                    if 0<=ya-(h+x['size'])<4*4 or 0<=h-(ya+y['size'])<4*4: A[id(x)]=(h,'neighbour');break
    if len(A)==n0: break
V=votes();by=collections.defaultdict(list)
for x in J:
    if id(x) in A: by[A[id(x)][0]].append((x,A[id(x)][1]))
R={};amb=0;rank={'called':0,'unique':1,'neighbour':2}
for ad,l in by.items():
    l.sort(key=lambda q:rank[q[1]]);names={q[0]['name'] for q in l}
    if len(names)>1 and len([q for q in l if q[1]==l[0][1]])>1: amb+=1;continue
    x,h=l[0];R[ad]=dict(name=x['name'],file=x['file'],size=x['size'],how=h)
# contradiction test: an accepted function that others call at a different address
con=[(hex(ad),r['name'],[hex(a) for a in V[('',r['name'])]]) for ad,r in R.items() if V.get(('',r['name'])) and ad not in V[('',r['name'])]]
cnt=collections.Counter(r['how'] for r in R.values());B=sum(r['size'] for r in R.values())
E={}
for (f,n),c in V.items():
    a,k=c.most_common(1)[0]
    if k>=1 and k==sum(c.values()) and a not in R and 0x80004000<=a<0x803B6700: E.setdefault(a,collections.Counter())[n]+=k
E={'%08X'%a:list(c.elements())[0] for a,c in E.items() if len(c)==1}
json.dump({'%08X'%a:R[a] for a in sorted(R)},open(OUT,'w'),indent=0);json.dump(E,open(REF,'w'),indent=0)
print('accepted',len(R),dict(cnt),'bytes',B,'of',0x23014C,'%.1f%%'%(100*B/0x23014C),'ambiguous',amb,'contradictions',len(con),con[:6])
print('extra names from references',len(E),'functions',sum(int(a,16) in SZ and int(a,16)<0x802433AC for a in E))
lo=[(ad,r) for ad,r in R.items() if ad<0x80124C00];print('matches inside game code region',len(lo),[(hex(a),r['name'],r['how'],r['size']) for a,r in lo[:12]])
full=[]
for f,v in F.items():
    q=[A[id(x)][0] for x in v if id(x) in A and R.get(A[id(x)][0],{}).get('file')==f]
    if q and len(q)==len(v): full.append(f)
print('files with every function matched',len(full))
