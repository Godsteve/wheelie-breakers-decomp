"""Rewrite m2c drafts: virtual calls become real C++ virtual calls, arguments that nobody sets are removed.
usage: python tools/wb/virt.py [region ...]     strict matches go to src_hand/ADDR.c, results to build/work/virt.json"""
import sys,os,re,json,itertools,collections,time
sys.path[:0]=['tools/wb'];import match as M,draft as D,strict as T,auto as A
from concurrent.futures import ProcessPoolExecutor
def close(s,i):
    d=0
    for k in range(i,len(s)):
        if s[k] in'([{': d+=1
        elif s[k] in')]}':
            d-=1
            if d==0: return k
    return -1
def split(s):
    o=[];d=0;c=''
    for ch in s:
        if ch in'([{': d+=1
        if ch in')]}': d-=1
        if ch==',' and d==0: o.append(c.strip());c=''
        else: c+=ch
    if c.strip(): o.append(c.strip())
    return o
bare=lambda e:re.sub(r'^\((?:void|\w+) \**\)\s*|^\(s32\)\s*|[() ]','',e)
def unset(s):
    """drop trailing arguments the caller never sets, and give those functions a local declaration without them"""
    loc={};pos=0
    while True:
        i=s.find('M2C_ERROR(/* Read from unset register')
        if i<0: break
        # find the call around it
        d=0;k=i
        while k>0:
            k-=1
            if s[k]==')': d+=1
            elif s[k]=='(':
                if d==0: break
                d-=1
        m=re.search(r'(\w+)$',s[:k])
        if not m or m[1] in('if','while','switch','return','M2C_FIELD'): return None,None
        e=close(s,k);a=split(s[k+1:e]);j=next((n for n,x in enumerate(a) if 'Read from unset register' in x),None)
        if j is None or any('Read from unset' not in x for x in a[j:]) : return None,None
        s=s[:k+1]+', '.join(a[:j])+s[e:];loc[m[1]]=j
    return s,loc
def vcalls(s):
    """returns text with virtual calls and the class declarations"""
    C={};names={}
    def slot(N,off,ret,at):
        for v in range(9):
            c=C.setdefault((N,v),{})
            if c.setdefault(off,(ret,at))==(ret,at): return f"Obj{N:X}"+(f'_{v}' if v else '')
    n=0
    while True:
        best=None
        for m in re.finditer(r'M2C_FIELD\(',s):
            e=close(s,m.end()-1);a=split(s[m.end():e])
            if len(a)==3 and re.search(r'\(\*\*\)\(',a[1]) and s[e+1:e+2]=='(' and re.fullmatch(r'0x[0-9A-F]+|\d+',a[2]):
                e2=close(s,e+1);inner=s[m.start()+4:e2]
                if re.search(r'\(\*\*\)\(.*?\), (?:0x\w+|\d+)\)\(',s[m.end():e]) and re.search(r'\(\*\*\)\(',a[0]) or re.search(r'\(\*\*\)\(',s[e+2:e2]): continue
                best=(m.start(),e,e2,a);break
        if not best: break
        b,e,e2,a=best;vt=a[0];off=int(a[2],0);q=re.fullmatch(r'M2C_FIELD\((.*), void \*\*, (0x[0-9A-F]+|\d+)\)',vt,re.S)
        if q and close(vt,9)==len(vt)-1: obj,N=split(vt[10:-1])[0],int(q[2],0)
        elif re.fullmatch(r'(.+)->(?:base\.)*(?:vtable|vt|vtbl)',vt): obj=re.sub(r'->(?:base\.)*(?:vtable|vt|vtbl)$','',vt);N=None
        elif vt.startswith('*'): obj,N=vt[1:],0
        elif vt.startswith('(void *) *') : obj,N=vt[10:],0
        else: return None
        if N is None: N=0x10
        if off<8 or off&3 or N&3: return None
        t=re.fullmatch(r'(.+?)\s*\(\*\*\)\((.*)\)',a[1],re.S);ret=t[1].replace('M2C_UNK','void').strip();at=[x.replace('M2C_UNK','s32') for x in split(t[2])];ar=split(s[e+2:e2])
        if at==['void']: at=[]
        if ar and len(ar)==len(at) and at[0]!='f32' and at[0]!='f64': ar=ar[1:];at=at[1:]
        elif len(ar)!=len(at): at=['s32']*len(ar)
        cls=slot(N,off,ret,tuple(at));n+=1
        call=f"(({cls} *) {obj if re.fullmatch(r'[\w]+',obj) else '('+obj+')'})->f{off:02X}({', '.join(f'({x}) {y}' if '*' in x or x=='s32' else y for x,y in zip(at,ar))})"
        if ret=='void' and not re.search(r'(^|[;{}]|\*/)\s*$',s[:b]): return None if s[:b].rstrip()[-1:] not in(')',) else None
        s=s[:b]+call+s[e2+1:]
    if not n: return s,'',0
    o=''
    for (N,v),c in sorted(C.items()):
        o+=f"class Obj{N:X}{'_%d'%v if v else ''} {{\npublic:\n"+(f'    u8 data[0x{N:X}];\n' if N else '')
        for k in range(8,max(c)+4,4): r,a=c.get(k,('void',()));o+=f"    virtual {r} f{k:02X}({', '.join(a)});\n"
        o+='};\n'
    return s,o,n
def casts(s,protos,g):
    """C++ wants casts where C does not"""
    ty={m[2]:m[1] for m in re.finditer(r'^\s+((?:\w+) \**)(\w+);$',s,re.M) if '*' in m[1]}
    s=re.sub(r'^(\s+)(\w+) = ([^\n;]+);$',lambda m:f'{m[1]}{m[2]} = ({ty[m[2]]}) ({m[3]});' if m[2] in ty and m[3]!='NULL' else m[0],s,flags=re.M)
    pos=0
    for m in list(re.finditer(r'\b([A-Za-z_]\w*)\(',s))[::-1]:
        p=protos.get(m[1])
        if not p: continue
        e=close(s,m.end()-1);a=split(s[m.end():e]);t=[re.sub(r'\b\w+$','',x).strip() for x in split(p)]
        if len(a)!=len(t) or s[m.start()-1:m.start()] in('*',) and s[e+1:e+3]==' {' : continue
        if re.search(r'\{\s*$',s[e+1:e+3]) : continue
        s=s[:m.end()]+', '.join(f'({y}) {x}' if '*' in y or y=='s32' else x for x,y in zip(a,t))+s[e:]
    return s
def build(s0,n,g,typed,loc,mode):
    """text of the whole file part (declarations + function), without the region header"""
    r=vcalls(s0)
    if r is None: return None
    s,cl,k=r;s=re.sub(r'[ \t]*/\* (extern|static) \*/','',s)
    i=next((m.start() for m in re.finditer(r'^[^\s/#*][^;\n]*\)\s*\{\s*$',s,re.M)),None)
    if i is None: return None
    dec,fn=s[:i],s[i:];ca=set(re.findall(r'\b([A-Za-z_]\w*)\(',fn))-{n};P={}
    for q in dec.split('\n'):
        m=re.match(r'(?:extern )?([\w \*]+?)\b(\w+)\((.*)\);$',q.strip())
        if m: P[m[2]]=(m[1].strip(),m[3])
    for c in ca:
        if typed and c in D.CTX[g] and c not in P:
            m=re.match(r'([\w \*]+?)\b(\w+)\((.*)\);$',D.CTX[g][c].strip());P[c]=(m[1].strip(),m[3])
    for c,j in (loc or {}).items():
        if c in P: P[c]=(P[c][0],', '.join(split(P[c][1])[:j]) or 'void')
    for c in list(P):
        n_=[]
        for m in re.finditer(r'\b%s\('%c,fn):
            e=close(fn,m.end()-1)
            if e>0: n_.append(len(split(fn[m.end():e])))
        a_=[] if P[c][1].strip() in('','void') else split(P[c][1])
        if n_ and len(set(n_))==1 and '...' not in P[c][1] and n_[0]!=len(a_): P[c]=(P[c][0],', '.join((a_+['s32']*9)[:n_[0]]) or 'void')
    if k and mode=='cpp': fn=re.sub(r'\*\((M2C_FIELD\([^()]*(?:\([^()]*\)[^()]*)*\)) \+ (\w+)\)',r'*(s32 *)((s32) \1 + \2)',fn)
    var='\n'.join(q for q in dec.split('\n') if q.strip() and not re.search(r'\(.*\);$',q.strip()))
    if k and mode=='cpp':
        P={c:(a,b.replace('M2C_UNK (*)','s32 (*)') if b.strip() else '...') for c,(a,b) in P.items()}
        fn=casts(fn,{c:b for c,(a,b) in P.items() if b not in('void','...') and '(*)' not in b},g)
        pr='\n'.join(f"{a}{'' if a.endswith('*') else ' '}{c}({b});".replace('M2C_UNK','s32') for c,(a,b) in sorted(P.items()))
        return '#pragma cplusplus on\n'+cl+'extern "C" {\n'+pr+'\n'+var+'\n'+fn.rstrip()+'\n}\n#pragma cplusplus reset\n'
    if k: return None
    pr='\n'.join(f"{a}{'' if a.endswith('*') else ' '}{c}({b});" for c,(a,b) in sorted(P.items()))
    return pr+'\n'+var+'\n'+fn
def work(ads):
    S=T.names();out=[]
    for ad in ads:
        _,n,z,g,p0,_,_=A.SC[ad];best=(-1,'');err=''
        for typed,O in((True,D.O2),(False,D.O1)):
            q=f'{O}/{ad}.c'
            if not os.path.exists(q): continue
            s=open(q,encoding='utf8').read()
            if 'Decompilation failure' in s or 'unknown instruction' in s: err='untranslated';continue
            loc={}
            if 'Read from unset register' in s:
                s,loc=unset(s)
                if s is None: err='unset';continue
            if 'M2C_ERROR' in s: err='other error';continue
            seen=set()
            for F in [()]+[c for r in(1,2) for c in itertools.combinations(A.FIX,r)]:
                t=s
                for f in F: t=f(t)
                if t in seen: continue
                seen.add(t)
                try: b=build(t,n,g,typed,loc,'cpp')
                except Exception as e: b=None;err=repr(e)[:80]
                if b is None: err=err or 'form';break
                v=A.test(ad,n,z,b,f'#include "wb/{g}.h"\n' if typed else '#include "types.h"\n#include "m2c_macros.h"\n',D.FL,S)
                if v>best[0]: best=(v,('typed ' if typed else 'plain ')+'+'.join(f.__name__ for f in F))
                if v==100:
                    if not os.path.exists(f'src_hand/{ad}.c'): open(f'src_hand/{ad}.c','w',encoding='utf8').write(b)
                    break
                if v==0 and not F: open(f'build/work/virt_bad_{ad}.c','w',encoding='utf8').write(b);err='compile'
                if v==0: break
            if best[0]==100: break
        out.append((ad,n,z,g)+best+(err,))
    return out
if __name__=='__main__':
    t=time.time();only=sys.argv[1:];ads=[]
    for a,x in A.SC.items():
        if x[4]==100 or os.path.exists(f'src_hand/{a}.c') or (only and x[3] not in only) or x[2]>1500: continue
        s=''.join(open(f'{O}/{a}.c',encoding='utf8').read() for O in(D.O1,D.O2) if os.path.exists(f'{O}/{a}.c'))
        if '(**)(' in s or 'Read from unset register' in s: ads.append(a)
    ads=ads[:int(os.environ.get('MAX','99999'))]
    with ProcessPoolExecutor(8,initializer=D.load) as ex: R=[y for x in ex.map(work,[ads[i::64] for i in range(64)]) for y in x]
    json.dump(R,open('build/work/virt.json','w'));print(only,'tried',len(R),'exact',sum(r[4]==100 for r in R),'80+',sum(80<=r[4]<100 for r in R),'not compiled',sum(r[4]<=0 for r in R),collections.Counter(r[6] for r in R if r[4]<=0).most_common(6),collections.Counter(r[5] for r in R if r[4]==100).most_common(6),'seconds',round(time.time()-t))
