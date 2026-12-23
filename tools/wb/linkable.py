"""List library files whose functions all match and whose object holds only code: these can be linked from source. Writes config/RYOEA4/linked.json"""
import json,struct,os,collections
r=json.load(open('build/RYOEA4/report.json'));L=json.load(open('config/RYOEA4/libs.json'));K={f.rsplit('.',1)[0]:f for f in L};U=struct.unpack_from;out=[];why=collections.Counter()
for u in r['units']:
    f=K.get(u['name'].split('/',1)[1]);m=u['measures']
    if not f: continue
    if m.get('matched_functions')!=m.get('total_functions'): why['functions differ']+=1;continue
    b=open('build/RYOEA4/src/'+f.rsplit('.',1)[0]+'.o','rb').read();sh=U('>I',b,0x20)[0];n,sx=U('>HH',b,0x30);H=[U('>10I',b,sh+40*i) for i in range(n)];nm=lambda o:b[H[sx][4]+o:b.index(b'\0',H[sx][4]+o)].decode()
    d=[nm(h[0]) for h in H if h[5] and h[2]&2 and nm(h[0])!='.text'];t=sum(h[5] for h in H if nm(h[0])=='.text')
    if d: why['has data '+','.join(sorted(set(d)))]+=1;continue
    if abs(t-int(m['total_code']))>32: why['extra unused code']+=1;continue
    out.append(f)
json.dump(out,open('config/RYOEA4/linked.json','w'),indent=0);print(len(out),why.most_common(14));print(out[:60])
