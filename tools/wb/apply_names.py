"""Write docs/names/*.json into config/RYOEA4/symbols.txt. Exact library matches win. Also writes docs/functions.csv"""
import json,re,glob,csv,collections
V='config/RYOEA4/symbols.txt';R=json.load(open('build/work/naming_result.json',encoding='utf8'));L=json.load(open('docs/library_matches.json'))
fix={};down={}
for c in R['checks']:
    for w in c.get('wrong',[]): fix[w['addr'].upper()]=w['correct'] if re.fullmatch(r'\w+',w['correct']) else None
    for w in c.get('downgrade',[]): down[w['addr'].upper()]=w['to']
N={}
for f in sorted(glob.glob('docs/names/*.json')):
    J=json.load(open(f,encoding='utf8'));o=[]
    for x in J:
        a=x['addr'].upper()
        if a in fix:
            if not fix[a]: continue
            if x['name']!=fix[a]: x['evidence']='corrected by checker (was %s). '%x['name']+x.get('evidence','');x['name']=fix[a]
        if a in down: x['confidence']=down[a]
        o.append(x);N.setdefault(a,dict(x,region=f.replace('\\','/').split('/')[-1][:-5]))
    json.dump(o,open(f,'w',encoding='utf8'),indent=0,ensure_ascii=False)
for r in ('8014E588',):
    if r in N: N[r]['name']='__construct_new_array'
lines=open(V,encoding='utf8').read().split('\n');used={m[1] for l in lines if (m:=re.match(r'(\S+) = ',l))};out=[];n=0;rows=[];kept=collections.Counter()
for l in lines:
    m=re.match(r'(\S+) = (\.?\w+:0x(\w+);)(.*)',l)
    if m:
        a=m[3].upper();x=N.get(a);auto=re.match(r'(fn|lbl|jumptable|gap|@)_?\w*[0-9A-F]{8}\w*$',m[1]);isf='type:function' in l
        if x and auto and 'type:label' not in l and (isf or x.get('kind')!='function') and not x['name'].startswith('gap_'):
            nm=x['name']
            if nm in used: nm=f'{nm}_{a}'
            used.add(nm);l=f'{nm} = {m[2]}{m[4]}';n+=1
        nm=l.split(' = ')[0]
        if isf:
            z=re.search(r'size:0x(\w+)',l);ex=a in L and L[a]['name']==nm
            rows.append([a,z[1] if z else '',nm,'exact match' if ex else (x or {}).get('confidence','tool' if not auto else 'none'),L[a]['file'] if ex else (x or {}).get('file',''),(x or {}).get('region',''),(x or {}).get('evidence','')])
    out.append(l)
open(V,'w',encoding='utf8',newline='\n').write('\n'.join(out))
csv.writer(open('docs/functions.csv','w',encoding='utf8',newline='')).writerows([['address','size','name','confidence','file','region','evidence']]+rows)
print('renamed',n,'functions',len(rows),collections.Counter(r[3] for r in rows))
