import json
r=json.load(open('build/RYOEA4/report.json'));m=r['measures'];print({k:m[k] for k in m if 'matched' in k})
ex={x[1]:x for x in json.load(open('build/work/score.json')) if x[4]==100 and 0x80013260<=int(x[0],16)<0x80124C00}
bad=[(f['name'],f.get('fuzzy_match_percent'),u['name']) for u in r['units'] if '/game/' in u['name'] for f in u.get('functions',[]) if f['name'] in ex and f.get('fuzzy_match_percent')!=100]
print('objdiff disagrees',len(bad),bad[:8])
