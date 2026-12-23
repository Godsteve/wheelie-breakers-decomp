"""Put the proven library matches into the project: names in symbols.txt, file ranges in splits.txt, sources in libs/ogws, list in config/RYOEA4/libs.json"""
import sys,re,json,os,shutil,collections
sys.path.insert(0,'tools/wb');import match as M
V='config/RYOEA4';L={int(a,16):r for a,r in json.load(open('docs/library_matches.json')).items()};E={int(a,16):n for a,n in json.load(open('build/work/lib_refs.json')).items()}
S=M.syms();FN=sorted((a,z) for n,(a,z) in S.items() if z and (0x80013260<=a<0x802433AC));END={a:a+z for a,z in FN}
# file ranges
D=collections.defaultdict(list)
for a,r in L.items():
    if 0x80124C00<=a<0x802433AC and r['file']!='runtime/__init_cpp_exceptions.cpp': D[r['file']].append(a)
def runs(q):      # largest group of matches lying close together
    q=sorted(q);G=[[q[0]]]
    for a in q[1:]:
        if a-END.get(G[-1][-1],G[-1][-1])>0x3000: G.append([])
        G[-1].append(a)
    return max(G,key=lambda g:sum(L[a]['size'] for a in g))
R=sorted((min(g),max(END[a] for a in g),f) for f,g in((f,runs(q)) for f,q in D.items()))
own={}
for f,q in D.items():
    for a in q: own[a]=f
keep=[]
for s,e,f in R:      # drop ranges that hold another file's functions
    o={own[a] for a,_ in FN if s<=a<e and a in own}
    if o<={f}: keep.append((s,e,f));continue
    best=[];cur=[]
    for a,z in FN:
        if not s<=a<e: continue
        w=own.get(a)
        if w==f: cur.append(a)
        elif w: best=max(best,cur,key=len);cur=[]
    best=max(best,cur,key=len)
    if best: keep.append((best[0],END[best[-1]],f))
keep.sort();K=[]
for s,e,f in keep:
    if K and s<K[-1][1]:
        if e-s>K[-1][1]-K[-1][0]: K[-1]=(s,e,f)
    else: K.append((s,e,f))
al=[(s,(e+3)&~3,f) for s,e,f in K]
# names
cnt=collections.Counter([r['name'] for r in L.values()]);lines=open(V+'/symbols.txt').read().split('\n');have={m[1] for l in lines if (m:=re.match(r'(\S+) = ',l))};n=0;o=[]
for l in lines:
    m=re.match(r'(\S+) = (\.\w+:0x(\w+);)(.*)',l)
    if m and re.match(r'(fn|lbl|jumptable|gap|@)_?\w*[0-9A-F]{8}$',m[1]):
        a=int(m[3],16);x=L[a]['name'] if a in L else E.get(a);dup=x and (cnt[x]>1)
        if x and (dup or x not in have) and '$' not in x and ('type:function' in l or not a in FN):
            t=m[4]
            if dup: t=re.sub(r' scope:\w+','',t)+' scope:local'
            l=f'{x} = {m[2]}{t}';have.add(x);n+=1
    o.append(l)
open(V+'/symbols.txt','w',newline='\n').write('\n'.join(o))
old=set(json.load(open(V+'/libs.json'))) if os.path.exists(V+'/libs.json') else set()
B=[b for b in open(V+'/splits.txt').read().strip('\n').split('\n\n') if b.split(':')[0].replace('ogws/','') not in old|{f for _,_,f in al} and not b.startswith('#')]
s='\n\n'.join(b.strip('\n') for b in B)+'\n'
for a,b,f in al: s+=f'\n{f}:\n\t.text       start:0x{a:08X} end:0x{b:08X}\n'
open(V+'/splits.txt','w',newline='\n').write(s);json.dump([f for _,_,f in al],open(V+'/libs.json','w'),indent=0)
if not os.path.exists('libs/ogws'):
    for d in('src','include'): shutil.copytree('build/ogws/'+d,'libs/ogws/'+d,ignore=shutil.ignore_patterns('Pack','*.pch'))
    for d in('LICENSE','README.md'): shutil.copy('build/ogws/'+d,'libs/ogws/'+d)
for p in __import__('glob').glob('libs/ogws/**/*.*',recursive=True):      # sjiswrap needs UTF-8
    if p.endswith(('.h','.c','.cpp','.hpp')):
        b=open(p,'rb').read()
        try: b.decode('utf8')
        except UnicodeDecodeError: open(p,'wb').write(b.decode('cp1252',errors='replace').encode('utf8'));print('converted',p)
print('names',n,'library files',len(al),'bytes covered',sum(b-a for a,b,_ in al),'matched bytes inside',sum(r['size'] for a,r in L.items() if any(s<=a<e and f==r['file'] for s,e,f in al)))
