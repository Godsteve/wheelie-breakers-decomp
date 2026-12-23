"""Decompile functions with m2c, one file per function: build/RYOEA4/m2c/<ADDRESS>.c, table in _status.json
usage: python tools/wb/m2c_all.py [-k] [context.h] [ADDRESS ...]     -k = keep existing files"""
import os,re,sys,glob,json,io,contextlib,collections,time
from concurrent.futures import ProcessPoolExecutor
V='RYOEA4';A=f'build/{V}/asm';O=f'build/{V}/m2c'
CC=r'(?:beq|bne|blt|bgt|ble|bge|bso|bns|bdnz|bdz)[+-]?'
def prep(n,b):
    """Rewrite assembly that m2c cannot read, without changing what it does."""
    L=b.rstrip('\n').split('\n');tail=[];own=False
    for i,l in enumerate(L):
        m=re.search(r'\*/\s+(b[a-z]*[+-]?) ((?:cr\d, )?)("?[A-Za-z_][^\s,]*"?)$',l)
        if m and m[1]!='bl' and m[3].strip('"')==n: L[i]=l[:m.start(1)]+f'{m[1]} {m[2]}.L_self';own=True;continue      # loop back to the start
        if m and re.fullmatch(CC,m[1]) and not re.fullmatch(r'cr\d',m[3]): L[i]=l[:m.start(1)]+f'{m[1]} {m[2]}.L_t{i}';tail.append((i,m[3]));continue   # conditional jump into another function
        if m and m[1]=='b': L[i]=l[:m.start(1)]+f'bl {m[3]}\n'+l[:m.start(1)]+'blr';continue                                  # jump into another function = call and return
        if re.search(r'\*/\s+bctr$',l):
            r=next((re.search(r'mtctr (r\d+)',q)[1] for q in reversed(L[:i]) if 'mtctr' in q),None)
            d=next((q for q in reversed(L[:i]) if re.search(r'\*/\s+l\w+ %s,'%r,q)),'')
            if 'lwzx' not in d or 'jumptable_' not in b: L[i]=l[:-4]+'bctrl\n'+l[:-4]+'blr'                                                       # virtual call at the end of a function
    c='/* 00000000 00000000  00 00 00 00 */\t'
    for i,x in tail: L.append(f'.L_t{i}:\n{c}bl {x}\n{c}blr')
    return ('.L_self:\n' if own else '')+'\n'.join(L)+'\n'
def scan(only):
    J={};F={}
    for s in glob.glob(A+'/**/*.s',recursive=True):
        t=open(s,encoding='utf8').read()
        for m in re.finditer(r'^\.obj "?(jumptable_\w+)"?, \w+\n(?:.*\n)*?\.endobj.*',t,re.M): J[m[1]]=m[0]
        for m in re.finditer(r'^\.fn (\S+), \w+\n((?:.*\n)*?)\.endfn',t,re.M):
            a=re.search(r'/\* ([0-9A-F]{8}) ',m[2])
            if a and (not only or a[1] in only): F[a[1]]=(m[1].strip('"'),m[1],m[2])
    return [(a,n,'.text\n.balign 4\n.fn '+q+', global\n'+prep(n,b)+'.endfn '+q+'\n',[J[j] for j in sorted(set(re.findall(r'jumptable_\w+',b))) if j in J]) for a,(n,q,b) in sorted(F.items())]
def init():
    sys.path[:0]=['build/m2c','build/py'];sys.setrecursionlimit(20000)
def run(a):
    import m2c.main as M
    ad,n,t,jt,ctx=a;p=f'{O}/_in_{ad}.s';open(p,'w',encoding='utf8').write(t+(('.data\n'+'\n'.join(jt)+'\n') if jt else ''))
    o=io.StringIO();e=io.StringIO();t0=time.time()
    try:
        with contextlib.redirect_stdout(o),contextlib.redirect_stderr(e): M.run(M.parse_flags(['-t','ppc-mwcc-c++','--globals=used','--valid-syntax']+(['--context',ctx] if ctx else [])+[p]))
    except SystemExit: pass
    except Exception as x: e.write(repr(x))
    os.remove(p);o=o.getvalue();open(f'{O}/{ad}.c','w',encoding='utf8').write(o or '/* m2c failed: '+e.getvalue()[-400:]+' */\n')
    m=re.search(r'Decompilation failure[^\n]*\n(.*?)\*/',o,re.S)
    return ad,n,(' '.join(m[1].split()) if m else '' if o else 'crash '+e.getvalue()[-160:]),o.count('M2C_ERROR'),round(time.time()-t0,2)
if __name__=='__main__':
    os.makedirs(O,exist_ok=True);ar=sys.argv[1:];ctx=next((x for x in ar if x.endswith('.h')),None);only={x.upper() for x in ar if not x.endswith('.h') and x!='-k'}
    W=[w+(ctx,) for w in scan(only) if not('-k' in ar and os.path.exists(f'{O}/{w[0]}.c'))];t=time.time()
    with ProcessPoolExecutor(6,initializer=init) as ex: R=list(ex.map(run,W,chunksize=16))
    if not only and '-k' not in ar: json.dump(R,open(O+'/_status.json','w'))
    print('functions',len(R),'failed',sum(bool(r[2]) for r in R),'with untranslated instructions',sum(bool(r[3]) for r in R),'seconds',round(time.time()-t),'slowest',sorted((r[4],r[0]) for r in R)[-3:])
    for k,c in collections.Counter(re.sub(r'\w*[0-9A-F]{8}\w*|line \d+','X',r[2])[:120] for r in R if r[2]).most_common(8): print(c,k)
