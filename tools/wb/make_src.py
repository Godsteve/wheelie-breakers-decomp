"""Build src/ from the best C we have. Functions that match exactly are active; the others are kept as drafts inside #if 0.
Hand-written functions in src_hand/ADDR.c win over generated ones. Also writes the game file ranges into splits.txt and config/RYOEA4/game.json
usage: python tools/wb/make_src.py"""
import re,os,sys,json,csv,collections,glob
sys.path[:0]=['tools/wb'];import match as M,draft as D
V='config/RYOEA4';SC={x[0]:x for x in json.load(open('build/work/score.json'))};D.load()
INIT=0x800064E0                                              # .init: start-up code
rows=[r for r in csv.DictReader(open('docs/functions.csv',encoding='utf8')) if 0x80013260<=int(r['address'],16)<0x802433AC or 0x80004000<=int(r['address'],16)<INIT]
# leave out what the library sources (libs/) already cover
LR=[(int(m[1],16),int(m[2],16)) for b in open(V+'/splits.txt').read().split('\n\n') if not b.startswith(('game/','lib/')) for m in re.finditer(r'\.text +start:0x(\w+) end:0x(\w+)',b)]
rows=[r for r in rows if not any(s<=int(r['address'],16)<e for s,e in LR)]
sz={a:z for a,z in M.syms().values() if z}
rows=[r for r in rows if int(r['address'],16) in sz]
SN={v[0]:k for k,v in M.syms().items() if v[1]}
for r in rows: r['name']=SN[int(r['address'],16)]
for m in re.finditer(r'\.init +start:0x(\w+) end:0x(\w+)',''.join(b for b in open(V+'/splits.txt').read().split('\n\n') if not b.startswith(('game/','lib/')))): rows=[r for r in rows if not int(m[1],16)<=int(r['address'],16)<int(m[2],16)]
# original files written as a whole: src_hand/units/NAME, first line /* wb-unit: FIRST LAST */
WHOLE={}
for p in sorted(glob.glob('src_hand/units/*.c*')):
    m=re.search(r'wb-unit: (\w{8}) (\w{8})',open(p,encoding='utf8').read());WHOLE[m[1]]=(m[2],p.replace('\\','/'))
def whole(ad): return next(((a,b,p) for a,(b,p) in WHOLE.items() if a<=ad<=b),None)
def path(r):
    f=(r['file'] or '').replace('\\','/');f=re.sub(r'^(src/)?(game/)?','',f) or f"{r['region'] or 'misc'}/unknown.cpp"
    return re.sub(r'[^\w/]','_',re.sub(r'\.(cpp|c|h)$','',f)).lower()
# contiguous runs become files; a name that returns later gets a number
runs=[]
for r in sorted(rows,key=lambda r:r['address']):
    p=path(r) if r['file'] or not runs else runs[-1][0];g=D.region(int(r['address'],16))
    prev=runs and int(runs[-1][2][-1]['address'],16);gap=prev and any(prev<s<=int(r['address'],16) for s,_ in LR)
    if runs and runs[-1][0]==p and runs[-1][1]==g and not gap: runs[-1][2].append(r)
    else: runs.append([p,g,[r]])
seen=collections.Counter();units=[]
for p,g,l in runs:
    seen[p]+=1;units.append((f"{'lib' if g in('sdk','libs') else 'game'}/{g}/{p.replace('/','_')}"+(f'_{seen[p]}' if seen[p]>1 else '')+'.c',g,l))
def split_decl(s):
    """externs and prototypes in front of a function -> moved into its body, so files do not disagree about guessed types"""
    i=next((m.start() for m in re.finditer(r'^[^\s/#*][^;\n]*\)\s*\{\s*$',s,re.M)),None)
    if i is None: return '',s
    return s[:i],s[i:]
def parse(q):
    q=q.strip();m=re.fullmatch(r'(?:extern |static )?(.+?)\b(\w+)\s*(\(.*\))?((?:\[[^\]]*\])*);',q)
    return (m[2],re.sub(r'\s+',' ',m[1]).strip(),m[3],m[4] or '') if m and not m[1].startswith('typedef') else None
def text(t,name,args,arr): return f"{t}{'' if t.endswith('*') else ' '}{name}{args or ''}{arr}"
HAND={}                                                      # other versions to try in place of src_hand/ADDR.c
def unit(f,g,l,off=()):
    """text of one file; off = functions to keep as reference only"""
    B=[];canon={};n=collections.Counter()
    def want(ad): return not(ad in off)
    for r in l:
        ad=r['address'];x=SC.get(ad);hand=HAND.get(ad,f'src_hand/{ad}.c');src=None;st='none';typed=False
        if os.path.exists(hand): src=open(hand,encoding='utf8').read();st='exact';typed=True
        elif os.path.exists(f'src_hand/unfinished/{ad}.c'): src=open(f'src_hand/unfinished/{ad}.c',encoding='utf8').read();st='draft';x=x or [ad,0,0,0,0,'']
        elif x and x[5]: src=open((D.O2 if x[5]=='typed' else D.O1)+f'/{ad}.c',encoding='utf8').read();st='exact' if x[4]==100 else 'draft';typed=x[5]=='typed'
        if st=='exact' and not want(ad): st='alone'
        n[st]+=1;dec=[]
        if src and st=='exact':
            src=re.sub(r'[ \t]*/\* (extern|static) \*/','',src);d,s=split_decl(src);notes=re.findall(r'^/\*.*?\*/[ \t]*$',d,re.M|re.S)      # notes above the function are not declarations
            ds=[q for q in re.sub(r'/\*.*?\*/','',d,flags=re.S).split('\n') if q.strip()]
            if typed:
                have={p[0] for q in ds if (p:=parse(q))};ds+=[D.CTX[g][c].strip() for c in sorted(set(re.findall(r'\b([A-Za-z_]\w*)\(',s))-{r['name']}) if c in D.CTX[g] and c not in have]
            P=[parse(q) for q in ds]
            if all(P): dec=P;src='\n'.join(notes+[s]);m=re.match(r'^([^\n]*?)\b(\w+)(\([^\n]*\))\s*\{',s);canon[r['name']]=(m[1].strip(),m[3],'') if m and m[2]==r['name'] else canon.get(r['name'])
            else: dec=None
        B.append((r,st,src,dec,x))
    canon={k:v for k,v in canon.items() if v};uses=collections.defaultdict(collections.Counter)
    for r,st,src,dec,x in B:
        for p in dec or []:
            if p[0] not in canon or p[0] in uses: uses[p[0]][p[1:]]+=1
    for k,c in uses.items(): canon.setdefault(k,c.most_common(1)[0][0])
    out=[]
    for r,st,src,dec,x in B:
        ad=r['address'];head=f"/* {ad} size 0x{sz[int(ad,16)]:X} {r['confidence']}: {r['evidence'].replace('*/','')[:200]} */\n"
        if st=='none': out.append(head+f"/* no C yet: {r['name']} */\n");continue
        if st in('draft','alone'): out.append(head+f"#if 0 /* {('draft, nearly the same, see docs/PATTERNS.md' if os.path.exists(f'src_hand/unfinished/{ad}.c') else 'draft, about %.0f%% the same'%x[4]) if st=='draft' else 'exact on its own, but not inside this file yet'} */\n{src.strip()}\n#endif\n");continue
        a=[];z=[]
        for nm,t,args,arr in dec or []:
            if canon[nm]!=(t,args,arr):
                if args: a.append(f"#define {nm} (({t} (*){args}){nm})")
                elif arr: a.append(f"#define {nm} (({t} *)&{nm})")
                else: a.append(f"#define {nm} (*({t} *)&{nm})")
                z.append(f'#undef {nm}')
        # inlining settings must not leak into the next function: with them the compiler can run for hours
        lk=re.search(r'^#pragma +(dont_inline|always_inline|inline_depth)',src,re.M) and not re.search(r'^#pragma +push',src,re.M)
        out.append(head+''.join(q+'\n' for q in a)+('#pragma push\n' if lk else '')+src.strip()+'\n'+('#pragma pop\n' if lk else '')+''.join(q+'\n' for q in z))
    a0=int(l[0]['address'],16);a1=int(l[-1]['address'],16);a1+=sz[a1]
    top=''.join(('' if t[1] else 'extern ')+text(t[0],k,t[1],t[2])+';\n' for k,t in sorted(canon.items()))
    return f'/* {f}  0x{a0:08X}-0x{a1:08X}. File name and borders are suggestions; see docs/regions/{g}.md. */\n#include "wb/{g}.h"\n\n{top}\n'+'\n'.join(out),n,a0,a1
def own_file(ad):
    """functions using the inline vector header define C++ types and helpers, so each gets its own file"""
    p=f'src_hand/{ad}.c';return whole(ad) is not None or os.path.exists(p) and re.search(r'nw4r_vec3|wb/vec_|wb-flags|wb-cc|wb-own-file|code_type',open(p,encoding='utf8').read()) is not None
def check(z):
    """compile the file; take out functions that break it or stop matching, until the rest is right"""
    f,g,l=z;off={r['address'] for r in l if own_file(r['address'])};why=collections.Counter()
    for k in range(60):
        t,n,a0,a1=unit(f,g,l,off);p='src/'+f;open(p,'w',encoding='utf8',newline='\n').write(t);F,e=M.comp(p,'GC/3.0a5.2',D.FL)
        L=t.split('\n')
        if F is None:
            if e=='timeout':                                             # functions pasted into each other without end: each gets its own file
                T={r['address'] for r in l if r['address'] not in off and os.path.exists(q:=f"src_hand/{r['address']}.c") and re.search(r'^#pragma +(always_inline on|inline_depth)',open(q,encoding='utf8').read(),re.M)}
                if T: off|=T;why['timeout']+=len(T);continue
            e2=[int(x) for x in re.findall(r'^#\s+(\d+):',e,re.M)];ln=e2[0] if e2 else 0
            ad=next((m[1] for q in reversed(L[:ln]) if (m:=re.match(r'/\* ([0-9A-F]{8}) size',q))),None)
            if ad is None or ad in off:
                ex=[r['address'] for r in l if r['address'] not in off and (SC.get(r['address'],[0]*5)[4]==100 or os.path.exists(f"src_hand/{r['address']}.c"))]
                if not ex: why['stuck '+' '.join(e.split())[-150:]]+=1;break
                nm=re.search(r'\b(\w+)\s*(?:\(|;|\[)',L[ln-1] if ln else '');ad=next((r['address'] for r in l if nm and r['name']==nm[1] and r['address'] in ex),ex[-1])
            off.add(ad);why['compile']+=1;continue
        bad=set()
        for r in l:
            ad=r['address']
            if ad in off or not(os.path.exists(f'src_hand/{ad}.c') or SC.get(ad,[0]*5)[4]==100): continue
            q=F.get(r['name'])
            if not q or M.cmpf(q[0],q[1],int(ad,16),sz[int(ad,16)])[0]: bad.add(ad)
        if not bad: break
        off|=bad;why['differs in file']+=len(bad)
    return (f,a0,a1,dict(n),dict(why)),off
def single(u,g,r):
    """one function that cannot share a file with its neighbours (its own type or C++ declarations clash): its own file"""
    ad=r['address'];n=r['name'];src=open(f'src_hand/{ad}.c',encoding='utf8').read() if os.path.exists(f'src_hand/{ad}.c') else open((D.O2 if SC[ad][5]=='typed' else D.O1)+f'/{ad}.c',encoding='utf8').read()
    src=re.sub(r'[ \t]*/\* (extern|static) \*/','',src);a0=int(ad,16);f=f"{u[:-2]}__{ad}.c"
    if n.startswith('__sinit_') and n not in src: f=f"{u[:-2]}__{ad}/{n[8:-4].lstrip(chr(92))}.cpp"                    # made by the compiler, which names it after the file
    p='src/'+f;os.makedirs(os.path.dirname(p),exist_ok=True)
    pro=[D.CTX[g][c].strip() for c in sorted(set(re.findall(r'\b([A-Za-z_]\w*)\s*\(',src))) if c in D.CTX[g] and c!=n and not re.search(r'^\s*(?:extern )?(?:"C" )?[\w \*]+\b%s\s*\([^;{=]*\)\s*;'%c,src,re.M)]
    for P in(pro,[]):
        t=f"/* {f}: {n}. Belongs to {u}, kept apart because its declarations differ from its neighbours'. */\n/* {ad} size 0x{sz[a0]:X} {r['confidence']}: {r['evidence'].replace('*/','')[:200]} */\n#include \"wb/{g}.h\"\n\n"+''.join(q+'\n' for q in P)+src.strip()+'\n'
        open(p,'w',encoding='utf8',newline='\n').write(t);F,e=M.comp(p,D.cc(src),D.flags(src));q=(F or {}).get(n)
        if q and not M.cmpf(q[0],q[1],a0,sz[a0])[0]: return f,a0,a0+sz[a0],{'exact':1},{}
    os.remove(p);return None
def complete(u,g,L,w):
    """an original file written as a whole"""
    a,b,p=w;src=open(p,encoding='utf8').read();f=f"{u[:-2]}__{a}{os.path.splitext(p)[1]}"
    if 'wb-raw' in src: f=f"{u[:-2]}__{a}/{(re.search(r'wb-name: (\S+)',src) or [0,os.path.basename(p)])[1]}"      # wb-name: the name the compiler has to see
    q='src/'+f;os.makedirs(os.path.dirname(q),exist_ok=True)
    raw='wb-raw' in src
    open(q,'w',encoding='utf8',newline='\n').write((f'/* {f}. Whole file, kept in {p} */\n' if raw else f'/* {f}. Whole file, kept in {p} */\n#include "wb/{g}.h"\n\n')+src);F,e=M.comp(q,D.cc(src),D.flags(src));bad=[]
    for r in L:
        x=(F or {}).get(r['name']);A=int(r['address'],16)
        if not x or M.cmpf(x[0],x[1],A,sz[A])[0]: bad.append(r['address'])
    if bad: print('UNIT',p,'not exact:',bad,e[:300],flush=True)
    A=int(L[-1]['address'],16);return f,int(L[0]['address'],16),A+sz[A],{'exact':len(L)-len(bad),'draft':len(bad)},{}
def full(z):
    """one planned file -> the files really written"""
    f,g,l=z;R,off=check(z)
    if not off: return [R]
    S={r['address']:single(f,g,r) for r in l if r['address'] in off and not whole(r['address'])};S={k:v for k,v in S.items() if v}
    for r in l:
        w=whole(r['address'])
        if w and r['address'] not in S:
            L=[q for q in l if w[0]<=q['address']<=w[1]];v=complete(f,g,L,w)
            for i,q in enumerate(L): S[q['address']]=None if i else v
    if not S: return [R]
    out=[];part=[];k=0
    def flush():
        nonlocal part,k
        if part: k+=1;out.extend(full((f if k==1 else f[:-2]+f'_part{k}.c',g,part)));part=[]      # a part can lose functions too
    for r in l:
        if r['address'] in S:
            flush()
            if S[r['address']]: out.append(S[r['address']])
        else: part.append(r)
    flush()
    if f not in {x[0] for x in out} and os.path.exists('src/'+f): os.remove('src/'+f)
    return out
def init(): D.load()
if __name__=='__main__':
    from concurrent.futures import ProcessPoolExecutor
    for f,_,_ in units: os.makedirs('src/'+os.path.dirname(f),exist_ok=True)
    with ProcessPoolExecutor(12) as ex: R=[x for y in ex.map(full,units) for x in y]
    N=collections.Counter();W=collections.Counter();sp=''
    for f,a0,a1,n,w in R:
        N.update(n);W.update(w);sp+=f'\n{f}:\n\t{".init" if a0<INIT else ".text"}       start:0x{a0:08X} end:0x{(a1+3)&~3:08X}\n'
    keep={r[0] for r in R}                                                  # leftovers of earlier runs: moved away so that src/ holds only what is used
    for t in('src/game','src/lib'):
        for d,_,X in os.walk(t):
            for x in X:
                q=os.path.join(d,x).replace('\\','/')[4:]
                if x.endswith(('.c','.cpp')) and q not in keep: os.makedirs(os.path.dirname('build/work/src_unused/'+q),exist_ok=True);os.replace('src/'+q,'build/work/src_unused/'+q)
    old=[b.strip('\n') for b in open(V+'/splits.txt').read().strip('\n').split('\n\n') if not b.startswith(('game/','lib/'))]
    open(V+'/splits.txt','w',newline='\n').write('\n\n'.join(old)+'\n'+sp);json.dump([r[0] for r in R],open(V+'/game.json','w'),indent=0);TX={r[0]:open('src/'+r[0],encoding='utf8').read() for r in R};json.dump({f:' '.join(D.extra(t)) for f,t in TX.items() if D.extra(t)},open(V+'/game_flags.json','w'),indent=0);json.dump({f:D.cc(t) for f,t in TX.items() if 'wb-cc:' in t},open(V+'/game_cc.json','w'),indent=0);print('files',len(R),dict(N),dict(W))
