"""Index of the program for naming work. Output build/RYOEA4/xref.json: {name:{addr,size,calls,callers,strings,data}}
usage: python tools/wb/xref.py            (rebuild)
       python tools/wb/xref.py NAME|ADDR  (show one function)
       python tools/wb/xref.py -s TEXT    (which functions use a string)"""
import re,glob,json,sys,struct,os
V='RYOEA4';P=f'build/{V}/xref.json'
def build():
    D=open(f'orig/{V}/sys/main.dol','rb').read();U=lambda o:struct.unpack_from('>I',D,o)[0]
    seg=[(U(0x48+4*i),U(4*i),U(0x90+4*i)) for i in range(18) if U(0x90+4*i)]
    def rd(a,n):
        for s,f,z in seg:
            if s<=a<s+z: return D[f+a-s:f+a-s+n]
        return b''
    def st(a):
        b=rd(a,300).split(b'\0')[0]
        if len(b)<3: return None
        try: t=b.decode('cp932')
        except UnicodeDecodeError: return None
        return t if all(c.isprintable() or c in '\n\r\t' for c in t) else None
    S={}
    for l in open(f'config/{V}/symbols.txt'):
        m=re.match(r'(\S+) = (\.?\w+):0x(\w+); // type:(\w+)(?: size:0x(\w+))?',l)
        if m: S[m[1]]=(int(m[3],16),int(m[5] or '0',16),m[4])
    X={};ptr={}
    vt={}
    for s in glob.glob(f'build/{V}/asm/**/*.s',recursive=True):
        t=open(s,encoding='utf8').read()
        for m in re.finditer(r'^\.obj (\S+), \w+\n((?:.*\n)*?)\.endobj',t,re.M):
            r=re.findall(r'\.4byte (\S+)',m[2]);r=[x.strip('"') for x in r if not x.startswith('0x')]
            if r: ptr[m[1].strip('"')]=r
        for m in re.finditer(r'^\.fn (\S+), \w+\n((?:.*\n)*?)\.endfn',t,re.M):
            n=m[1].strip('"');b=m[2];ca=re.findall(r'\*/\s+b[l]? (\S+)$',b,re.M);da=[x.strip('"') for x in re.findall(r'("@[^"]+"|[A-Za-z_][\w@$]*)@(?:ha|l|sda21)',b)]
            ad=re.search(r'/\* ([0-9A-F]{8}) ',b)[1];z=len(re.findall(r'^/\* [0-9A-F]{8} ',b,re.M))*4;X[n]={'addr':ad,'size':z,'calls':sorted({c.strip('"') for c in ca if not c.startswith('.L')}),'callers':[],'data':sorted(set(da)),'strings':[],'indirect':len(re.findall(r'\bbctrl\b',b))}
    for n,x in X.items():
        for c in x['calls']:
            if c in X: X[c]['callers'].append(n)
        for d in x['data']:
            if d in S and S[d][2]!='function':
                q=st(S[d][0]); 
                if q: x['strings'].append(q)
            for p in ptr.get(d,[]):
                if p in X: X[p].setdefault('in_table',[]).append(d) if d not in X[p].get('in_table',[]) else 0
                elif p in S and len(x['strings'])<60:
                    q=st(S[p][0]); 
                    if q: x['strings'].append(q)
    for d,r in ptr.items():
        for p in r:
            if p in X and d not in X[p].get('in_table',[]): X[p].setdefault('in_table',[]).append(d)
    json.dump(X,open(P,'w',encoding='utf8'),ensure_ascii=False,indent=0);print('functions',len(X),'with strings',sum(bool(x['strings']) for x in X.values()),'in tables',sum('in_table' in x for x in X.values()),'tables',len(ptr))
if __name__=='__main__':
    if len(sys.argv)<2: build();sys.exit()
    X=json.load(open(P,encoding='utf8'))
    if sys.argv[1]=='-s':
        for n,x in X.items():
            h=[q for q in x['strings'] if sys.argv[2].lower() in q.lower()]
            if h: print(n,h[:4])
    else:
        for n,x in X.items():
            if n==sys.argv[1] or x['addr']==sys.argv[1].upper(): print(n,json.dumps(x,ensure_ascii=False,indent=1))
