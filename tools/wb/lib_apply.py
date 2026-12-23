"""Choose the best source for every library file (Wii Sports, Wii Menu, Super Mario Galaxy, Mario Kart Wii) and put the choice and the official names into the project.
usage: python tools/wb/lib_apply.py [--write]    without --write only reports
in: build/work/{ipl,petari,mkw}_matches.json (tools/wb/libresolve.py), build/RYOEA4/report.json"""
import shutil,sys,re,json,os,glob,bisect,collections
sys.path[:0]=['tools/wb'];import match as M
W='--write' in sys.argv;KS=('ipl','petari','mkw');LP=tuple(k+'/' for k in KS)+('parts/',);V='config/RYOEA4';J=lambda p:json.load(open(p,encoding='utf8'))
S=M.syms();nm={a:n for n,(a,z) in S.items()};SZ={a:z for a,z in S.values()};LO,HI=0x80124C00,0x802433AC
r=J('build/RYOEA4/report.json');ok=set()
for u in r['units']:
    for f in u.get('functions',[]):
        if f.get('fuzzy_match_percent')==100: ok.add(int(f.get('metadata',{}).get('virtual_address') or S.get(f['name'],(0,))[0]))
B=[b.strip('\n') for b in open(V+'/splits.txt').read().strip('\n').split('\n\n')];linked=set(J(V+'/linked.json'));I=[]   # (start,end,weight,file,functions,kind)
for b in B:
    q=re.findall(r'\.text +start:0x(\w+) end:0x(\w+)',b);f=b.split(':')[0]
    if not q or f.startswith(('lib/','game/')+LP): continue
    s,e=(int(x,16) for x in q[0])
    if s<LO or e>HI: continue
    g=[a for a in ok if s<=a<e and SZ.get(a)];fix=f in linked or b.count('start:')>1 or 'runtime/class_arrays' in f
    I.append((s,e,sum(SZ[a] for a in g)+(10**7 if fix else 2),f,g,'old'))
LB=[(int(q[1],16),int(q[2],16)) for b in B if b.startswith(LP) for q in re.finditer(r'\.text +start:0x(\w+) end:0x(\w+)',b)]
gen={int(x[0],16) for x in J('build/work/score.json') if x[4]==100}|{int(os.path.basename(p)[:8],16) for p in glob.glob('src_hand/8*.c')}
alone=sorted(a for a in ok if LO<=a<HI and not any(s<=a<e for s,e,*_ in I) and (a in gen or not any(s<=a<e for s,e in LB)))      # exact in generated files
SRC={k:{int(a,16):x for a,x in J(f'build/work/{k}_matches.json').items() if int(a,16) in SZ} for k in KS}
for k,Q in SRC.items():
    D=collections.defaultdict(list)
    for a,x in Q.items():
        if LO<=a<HI: D[x['file']].append(a)
    for f,q in D.items():
        q.sort();G=[[q[0]]]
        for a in q[1:]:
            if a-(G[-1][-1]+SZ[G[-1][-1]])>0x2000: G.append([])
            G[-1].append(a)
        g=max(G,key=lambda g:sum(SZ[a] for a in g));n=sum(SZ[a] for a in g);s,e=g[0],(g[-1]+SZ[g[-1]]+3)&~3
        # another file's functions inside the range: keep the longest clean part
        own={a:x['file'] for a,x in Q.items()};best=[];cur=[]
        for a in sorted(a for a in own if s<=a<e):
            if own[a]==f: cur.append(a)
            else: best=max(best,cur,key=lambda c:sum(SZ[x] for x in c));cur=[]
        g=max(best,cur,key=lambda c:sum(SZ[x] for x in c));s,e=g[0],(g[-1]+SZ[g[-1]]+3)&~3
        I.append((s,e,sum(SZ[a] for a in g)-sum(SZ[a] for a in alone if s<=a<e)+{'ipl':3,'petari':2,'mkw':1}[k],f,g,k))
I=[i for i in I if i[2]>0];I.sort(key=lambda i:i[1]);E=[i[1] for i in I];T=[(0,None)]
for k,i in enumerate(I):
    p=bisect.bisect_right(E,i[0],0,k);w=T[p][0]+i[2];T.append((w,(p,k)) if w>T[k][0] else (T[k][0],None))
k=len(I);pick=[]
while k:
    c=T[k][1]
    if c: pick.append(I[c[1]]);k=c[0]
    else: k-=1
pick.sort();C=collections.Counter(p[5] for p in pick);cov=lambda a:any(p[0]<=a<p[1] for p in pick)
after={a for p in pick for a in p[4]}|{a for a in alone if not cov(a)};before={a for a in ok if LO<=a<HI}
print('newly exact',len(after-before),'bytes',sum(SZ[a] for a in after-before),'lost',[hex(a) for a in sorted(before-after)][:40]);print('files',dict(C),'library functions exact',len(before),'->',len(after),'bytes',sum(SZ.get(a,0) for a in before),'->',sum(SZ[a] for a in after),'lost',len(before-after))
# names
new={}
for p in('mkw_refs','petari_refs','ipl_refs'):
    for a,n in J(f'build/work/{p}.json').items(): new[int(a,16)]=(n,'ref')
for p in pick:
    if p[5]!='old':
        for a in p[4]: new[a]=(SRC[p[5]][a]['name'],'src')
keep={a for p in pick if p[5]=='old' for a in p[4]}
clean=lambda n:re.sub(r'(_|@)8[0-9A-F]{7}$','',n);cnt=collections.Counter(n for n,_ in new.values());ren={};dup={};skip=collections.Counter()
have=collections.Counter(clean(n) for n in S)
used=set(re.findall(r'\w+',''.join(open(p,encoding='utf8',errors='replace').read() for p in glob.glob('src_hand/*.c'))))
for a,(n,how) in new.items():
    o=nm.get(a)
    if not o or a<LO: skip['no symbol or game code']+=1;continue
    if a in keep and a in SZ and SZ[a]: skip['kept, its source uses our name']+=clean(o)!=n;continue
    if clean(o)==n and (how!='src' or o==n or '@' in o): continue
    if how=='ref' and not re.match(r'(fn|lbl|dtor|jumptable)_',o): skip['known only by reference, ours kept']+=1;continue
    if n[0]=='@' or '$' in n: skip['compiler name']+=1;continue
    if have[n]-(clean(o)==n) or cnt[n]>1:
        if how=='src' and (o not in used): dup[a]=n
        else: skip['name used twice']+=1
        continue
    if not re.fullmatch(r'\w+',n) and o in used: skip['not writable in C']+=1;continue
    ren[a]=n
print('renames',len(ren),'same name in several files',len(dup),dict(skip))
if not W: sys.exit()
old={i[3] for i in I if i[5]=='old'};P={p[3] for p in pick};drop=(old-P)
out=[b for b in B if b.split(':')[0] not in drop and not b.startswith(LP)]+[f'{p[3]}:\n\t.text       start:0x{p[0]:08X} end:0x{p[1]:08X}' for p in pick if p[5]!='old']
shutil.copy('build/work/ext_flags.json',V+'/ext_flags.json')
open(V+'/splits.txt','w',newline='\n').write('\n\n'.join(out)+'\n');json.dump([f for f in J(V+'/libs.json') if f not in drop],open(V+'/libs.json','w'),indent=0)
for k in KS: json.dump([p[3] for p in pick if p[5]==k],open(f'{V}/{k}.json','w'),indent=0)
L=open(V+'/symbols.txt').read().split('\n')
for i,l in enumerate(L):
    m=re.match(r'(\S+) = (\.\w+:0x(\w+);)(.*)',l)
    if m and (a:=int(m[3],16)) in ren|dup and 'type:label' not in l: L[i]=f"{ren.get(a) or dup[a]} = {m[2]}"+(m[4] if a in ren else re.sub(r' scope:\w+','',m[4])+' scope:local')
open(V+'/symbols.txt','w',newline='\n').write('\n'.join(L))
R={nm[a]:n for a,n in ren.items() if '@' not in nm[a]}
rx=re.compile(r'(?<![\w@])[A-Za-z_]\w*(?![\w@])')      # every word, looked up in R
def word(t): return rx.sub(lambda m:R.get(m[0],m[0]),t)
def deep(x):
    if isinstance(x,str): return word(x)
    if isinstance(x,list): return [deep(y) for y in x]
    if isinstance(x,dict): return {word(k):deep(v) for k,v in x.items()}
    return x
def sub(p):
    t=open(p,encoding='utf8').read()
    if p.endswith('.json'):
        x=json.loads(t);y=deep(x);u=t if x==y else json.dumps(y,indent=0 if t[:2] in('{\n','[\n') else None)
    else: u=word(t)
    if u!=t: open(p,'w',encoding='utf8',newline='\n').write(u);return 1
    return 0
F=['docs/functions.csv','build/work/score.json']+[p for d in('src_hand','include/wb','docs/names','docs/regions','docs/structs','build/RYOEA4/m2c','build/RYOEA4/m2c_typed') for p in glob.glob(d+'/*.*')]+glob.glob('build/work/*_ctx.h')
print('files with renamed functions',sum(map(sub,F)));json.dump({'%08X'%a:[nm[a],n] for a,n in {**ren,**dup}.items()},open('docs/library_renames.json','w'),indent=0)
