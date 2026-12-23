"""Choose one compiler setting per file of the ext_*.json results, then name the matches with libresolve.py.
usage: python tools/wb/ext_pick.py      out: build/work/{petari,mkw}_{lm,matches,refs}.json and ext_flags.json"""
import json,subprocess,sys,collections
FL={}
for p in('petari','mkw'):
    D=[d for d in json.load(open(f'build/work/ext_{p}.json'))]
    G=collections.defaultdict(list)
    for d in D: G[d['file']].append(d)
    L=[]
    for f,q in sorted(G.items()):
        sc=lambda d:(sum(x['size'] for x in d['f'] if x['open'] and len(x['hits'])==1),sum(x['size'] for x in d['f']))
        b=max(q,key=sc);FL[f]=b['variant']
        for x in b['f']:
            if not x['asm']: L.append(dict(file=f,i=x['i'],name=x['name'],size=x['size'],hits=x['hits'],rel=x['rel']))
    json.dump(L,open(f'build/work/{p}_lm.json','w'));print('==',p,'files',len(G),'functions',len(L),flush=True)
    subprocess.run([sys.executable,'tools/wb/libresolve.py',f'build/work/{p}_lm.json',f'build/work/{p}_matches.json',f'build/work/{p}_refs.json'])
json.dump(FL,open('build/work/ext_flags.json','w'),indent=0)
sys.path.insert(0,'tools/wb');import match as M
Y=M.syms();SZ={a:z for a,z in Y.values()};r=json.load(open('build/RYOEA4/report.json'))
ok={int(f.get('metadata',{}).get('virtual_address') or Y.get(f['name'],(0,))[0]) for u in r['units'] for f in u.get('functions',[]) if f.get('fuzzy_match_percent')==100}
got={}
for p in('petari','mkw'):
    for a,x in json.load(open(f'build/work/{p}_matches.json')).items():
        a=int(a,16)
        if a not in ok and 0x80124C00<=a<0x802433AC: got.setdefault(a,p)
print('open functions with a trusted match',len(got),'bytes',sum(SZ[a] for a in got),collections.Counter(got.values()))
