"""Give functions or variables another name everywhere (symbols, hand-written source, drafts, headers, notes). Swaps are allowed.
usage: python tools/wb/rename.py ADDR=NEWNAME [ADDR=NEWNAME ...]"""
import sys,re,json,glob
sys.path[:0]=['tools/wb'];import match as M
def apply(R,extra=()):
    rx=re.compile(r'(?<![\w@])[A-Za-z_]\w*(?![\w@])');w=lambda t:rx.sub(lambda m:R.get(m[0],m[0]),t)
    def deep(x): return w(x) if isinstance(x,str) else [deep(y) for y in x] if isinstance(x,list) else {w(k):deep(v) for k,v in x.items()} if isinstance(x,dict) else x
    n=0
    for p in ['docs/functions.csv','build/work/score.json',*extra]+[p for d in('src_hand','include/wb','docs/names','docs/regions','docs/structs','build/RYOEA4/m2c','build/RYOEA4/m2c_typed') for p in glob.glob(d+'/*.*')]+glob.glob('build/work/*_ctx.h'):
        t=open(p,encoding='utf8').read()
        if p.endswith('.json'): x=json.loads(t);y=deep(x);u=t if x==y else json.dumps(y,indent=0 if t[:2] in('{\n','[\n') else None)
        else: u=w(t)
        if u!=t: open(p,'w',encoding='utf8',newline='\n').write(u);n+=1
    return n
if __name__=='__main__':
    S=M.syms();nm={a:n for n,(a,z) in S.items()};R={nm[int(a,16)]:n for a,n in(x.split('=') for x in sys.argv[1:])};bad=[n for n in R.values() if n in S and n not in R]
    if bad: sys.exit('already used: '+' '.join(bad))
    print(R,'files changed',apply(R,['config/RYOEA4/symbols.txt']))
