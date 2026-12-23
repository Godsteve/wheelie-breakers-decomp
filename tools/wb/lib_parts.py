"""Let several library sources share one address range: every open function that some source (or a hand-written or generated file) proves
gets its own range. A source used more than once is included by small files in libs/parts/N/.
usage: python tools/wb/lib_parts.py [--write]     run after lib_apply.py --write and before make_src.py (rebuild_src.sh runs make_src.py)"""
import sys,re,json,os,glob,bisect,collections
sys.path[:0]=['tools/wb'];import match as M
W='--write' in sys.argv;V='config/RYOEA4';J=lambda p:json.load(open(p,encoding='utf8'));LO,HI=0x80124C00,0x802433AC
Y=M.syms();nm={a:n for n,(a,z) in Y.items()};SZ={a:z for a,z in Y.values()}
B=[b.strip('\n') for b in open(V+'/splits.txt',encoding='utf8').read().strip('\n').split('\n\n')]
KS=('ipl','petari','mkw');EXT=tuple(k+'/' for k in KS)
real=lambda f:f if f.startswith(EXT) else 'ogws/src/'+f                       # path below libs/
strip=lambda f:re.sub(r'^parts/\d+/','',f)
prov=collections.defaultdict(dict)                                           # file -> {address: name in that file}
for k in KS:
    for a,x in J(f'build/work/{k}_matches.json').items(): prov[x['file']][int(a,16)]=x['name']
for a,x in J('docs/library_matches.json').items(): prov['ogws/src/'+x['file']][int(a,16)]=x['name']
linked=set(J(V+'/linked.json'));cover=[];keep=[];whole=[]
for b in B:
    f=b.split(':')[0];q=re.findall(r'\.text +start:0x(\w+) end:0x(\w+)',b)
    if f.startswith(('game/','lib/')) or not q: keep.append(b);continue
    s,e=(int(x,16) for x in q[0]);g=strip(f)
    if not LO<=s<HI or any(x not in('.text','extab','extabindex','.ctors') for x in re.findall(r'^\s+(\S+) +start:',b,re.M)) or b.count('.text ')>1 or f in linked or 'class_arrays' in f or 'Runtime.PPCEABI' in f: keep.append(b);whole.append((s,e));continue
    cover.append((s,e,g if f.startswith('parts/') else real(f)))
r=J('build/RYOEA4/report.json')
for u in r['units']:                                                         # what the build itself has shown for the library files
    f=re.sub(r'^main/','',u['name'])
    if f.startswith(('game/','lib/')): continue
    for x in u.get('functions',[]):
        if x.get('fuzzy_match_percent')==100:
            a=int(x.get('metadata',{}).get('virtual_address') or Y.get(x['name'],(0,))[0]);c=next((c[2] for c in cover if c[0]<=a<c[1] and c[2].rsplit('.',1)[0].endswith(strip(f))),None)
            if c: prov[c].setdefault(a,nm.get(a))
gen={int(x[0],16) for x in J('build/work/score.json') if x[4]==100}|{int(os.path.basename(p)[:8],16) for p in glob.glob('src_hand/8*.c')}
UN=[tuple(int(x,16) for x in re.search(r'wb-unit: (\w{8}) (\w{8})',open(p,encoding='utf8').read()).groups()) for p in glob.glob('src_hand/units/*')]      # files written as a whole
hand={int(os.path.basename(p)[:8],16) for p in glob.glob('src_hand/8*.c')};off=set()                 # the library file is not right here, but our own version is
for u in r['units']:
    if u['name'].startswith(('main/game/','main/lib/')): continue
    for x in u.get('functions',[]):
        if x.get('fuzzy_match_percent')!=100:
            m=re.search(r'_(80[0-9A-F]{6})$',x['name']);a=Y[x['name']][0] if x['name'] in Y else int(m[1],16) if m else 0
            if a in hand: off.add(a)
# SoundArchive's forwarders: the function they jump to proves their name
FIX={}
for a in range(0x80206D90,0x80206DE8,8):
    w=M.U(M.rd(a+4,4),0)&0x3fffffc;n=nm.get((a+4+w-(0x4000000 if w&0x2000000 else 0))&0xffffffff,'')
    if 'SoundArchiveFileReader' in n: FIX[a]=('' if n.startswith(('ReadSoundArchivePlayerInfo','ReadPlayerInfo')) else 'detail_')+n.replace('Q44nw4r3snd6detail22SoundArchiveFileReader','Q34nw4r3snd12SoundArchive',1)
for f in ('ogws/src/nw4r/snd/snd_SoundArchive.cpp',):
    for a,n in FIX.items(): prov[f][a]=n
for f,q in prov.items():                                                     # the other versions spell some of them differently
    if not f.startswith('ogws/'):
        for a in FIX: q.pop(a,None)
gen-=set(FIX);taken={n.split('@')[0] for n,(a,z) in Y.items() if a not in FIX}
by=collections.defaultdict(list)
for f,q in prov.items():
    for a in q: by[a].append(f)
rank=lambda f:next((i for i,k in enumerate(('ogws','ipl','petari','mkw')) if f.startswith(k+'/')),9)
FN=sorted(a for a,z in SZ.items() if z and LO<=a<HI and M.rd(a,4) and not any(s<=a<e for s,e in whole));cover.sort();S=[c[0] for c in cover]
def cov(a):
    i=bisect.bisect_right(S,a)-1;return cover[i][2] if i>=0 and a<cover[i][1] else None
runs=[];prev=None;gain=collections.Counter();ren={}
for a in FN:
    c=cov(a);t=None
    if any(x<=a<=y for x,y in UN) or a in off: t='gen'
    elif c and a in prov[c]: t='gen' if a in hand and (prov[c][a] or nm[a])!=nm[a].split('@')[0] and '@' not in nm[a] else c
    elif prev and prev!='gen' and a in prov[prev]: t=prev;gain['other source']+=1
    elif a in gen: t='gen';gain['own code inside a library file']+=bool(c)
    elif by.get(a): t=min(by[a],key=rank);gain['other source']+=1
    elif c: t=prev if prev==c else c
    else: t='gen'
    if t!='gen' and t!=c:
        n=prov[t][a];o=nm[a].split('@')[0]
        if n!=o and a in hand: t='gen'                                        # our own version already goes by the name we use
        elif n!=o:
            if re.search(r'[@<>$\\]',n) or n in taken: gain['name not usable']+=1;t=c or 'gen'
            else: ren[a]=n
    if a in FIX and nm[a]!=FIX[a]: ren[a]=FIX[a]
    end=runs and runs[-1][1]
    if runs and runs[-1][2]==t and not any(end<=s<a for s,_ in whole): runs[-1][1]=a+SZ[a];runs[-1][3].append(a)
    else: runs.append([a,a+SZ[a],t,[a]])
    prev=t
U=collections.defaultdict(list)
for x in runs:
    if x[2]!='gen': U[x[2]].append(x)
out=[];parts=[];lists=collections.defaultdict(list)
for f,q in U.items():
    q=[x for x in q if any(a in prov[f] for a in x[3])] or q[:1];q.sort(key=lambda x:-(x[1]-x[0]))
    for i,x in enumerate(q):
        if i==0: p=f[len('ogws/src/'):] if f.startswith('ogws/src/') else f;lists[f.split('/')[0]].append(p)
        else: p=f'parts/{i+1}/{f}';parts.append(p)
        out.append((x[0],(x[1]+3)&~3,p))
out.sort();bad=[(hex(a[1]),hex(b[0])) for a,b in zip(out,out[1:]) if a[1]>b[0]]
print('SoundArchive names',{hex(a):n.split('__')[0] for a,n in FIX.items() if nm[a]!=n})
print('library files',len(U),'extra parts',len(parts),dict(gain),'renames',len(ren),'overlaps',bad[:3])
if not W or bad: sys.exit(1 if bad else 0)
have=collections.Counter(n.split('@')[0] for n in Y);L=open(V+'/symbols.txt',encoding='utf8').read().split('\n');R={}
for i,l in enumerate(L):
    m=re.match(r'(\S+) = (\.\w+:0x(\w+);)(.*)',l)
    if m and int(m[3],16) in ren and 'type:label' not in l:
        n=ren[int(m[3],16)];d=have[n]>0 and int(m[3],16) not in FIX
        L[i]=f'{n} = {m[2]}'+(re.sub(r' scope:\w+','',m[4])+' scope:local' if d else re.sub(r' scope:\w+','',m[4]) if int(m[3],16) in FIX else m[4])
        if not d and have[m[1]]==1: R[m[1]]=n
        have[n]+=1
open(V+'/symbols.txt','w',encoding='utf8',newline='\n').write('\n'.join(L))
import rename;print('files with renamed functions',rename.apply(R))
open(V+'/splits.txt','w',encoding='utf8',newline='\n').write('\n\n'.join(keep)+'\n\n'+'\n\n'.join(f'{p}:\n\t.text       start:0x{s:08X} end:0x{e:08X}' for s,e,p in out)+'\n')
kept={b.split(':')[0] for b in keep}
json.dump([f for f in J(V+'/libs.json') if f in kept]+[f for f in lists['ogws'] if f not in kept],open(V+'/libs.json','w'),indent=0)
for k in KS: json.dump([f for f in J(f'{V}/{k}.json') if f in kept]+[f for f in lists[k] if f not in kept],open(f'{V}/{k}.json','w'),indent=0)
json.dump(parts,open(V+'/parts.json','w'),indent=0)
for p in parts:
    os.makedirs(os.path.dirname('libs/'+p),exist_ok=True)
    open('libs/'+p,'w',encoding='utf8',newline='\n').write(f'/* another part of the same source file, see tools/wb/lib_parts.py */\n#include "libs/{strip(p)}"\n')
