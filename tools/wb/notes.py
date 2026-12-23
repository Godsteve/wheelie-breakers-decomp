"""Add notes and better names to matching functions without changing what they compile to.
usage: python tools/wb/notes.py list FROM TO [--all]    functions in an address range that still need a note or names
       python tools/wb/notes.py show ADDR [ADDR ...]    the function itself, without the declarations above it
       python tools/wb/notes.py apply FILE.json         {ADDR: {"note": text, "names": {old: new}, "lines": [[text of a line, note], ...]}}
A change is kept only if the function still compiles to exactly the original code."""
import sys,os,re,json,glob
sys.path[:0]=['tools/wb'];import check_hand as C
from concurrent.futures import ProcessPoolExecutor
CM=re.compile(r'/\*.*?\*/|//[^\n]*',re.S);BAD=re.compile(r'\b(?:temp|var|arg|phi)_?[rf]?\d\w*\b')
P=lambda a:f'src_hand/{a}.c'
def rd(a): return open(P(a),encoding='utf8').read()
def start(s):
    """where the function (with the remark right above it) begins"""
    L=s.split('\n');best=None
    for i,l in enumerate(L):
        if l and not l[0].isspace() and re.search(r'\w\(',l) and not l.startswith(('#','/','typedef','static inline','inline','class','struct','template','}','*')) and not l.rstrip().endswith(';'):
            j=i
            while j<len(L)-1 and '{' not in L[j] and ';' not in L[j]: j+=1
            if '{' in L[j]: best=i
    if best is None: return None
    return best
def head(L,i):
    j=i
    if j and L[j-1].rstrip().endswith('*/'):
        j-=1
        while j and '/*' not in L[j]: j-=1
    elif j and L[j-1].startswith('//'):
        while j and L[j-1].startswith('//'): j-=1
    return i if re.search(r'wb-[a-z]+',' '.join(L[j:i])) else j      # settings for the build are not a note
def need(a):
    s=rd(a);L=s.split('\n');i=start(s)
    if i is None: return 'unusual layout'
    q=[]
    if head(L,i)==i: q.append('no note')
    if BAD.search(CM.sub('',s)): q.append('names')
    return ' '.join(q)
def edit(a,e):
    s=rd(a);t=CM.sub('',s)
    for o,n in e.get('names',{}).items():
        if not re.fullmatch(r'[A-Za-z_]\w*',n) or re.search(r'\b%s\b'%n,t): return None,f'name {n} is taken or not valid'
        if re.search(r'(?:\.|->)\s*%s\b'%re.escape(o),t): return None,f'{o} is a field'
        s=re.sub(r'\b%s\b'%re.escape(o),n,s)
    L=s.split('\n');i=start(s)
    if i is None: return None,'unusual layout'
    for x,c in e.get('lines',[]):
        for o,n in e.get('names',{}).items(): x=re.sub(r'\b%s\b'%re.escape(o),n,x)
        k=[j for j in range(i+1,len(L)) if x.strip() and x.strip() in L[j]]
        if not k: return None,f'line not found: {x}'
        if '*/' in c or '\\' in c: return None,'bad note'
        ind=re.match(r'\s*',L[k[0]])[0]
        if re.match(r'\s*(else|\}|case|default)',L[k[0]]) and False: continue
        L.insert(k[0],f'{ind}/* {c.strip()} */')
    if e.get('note'):
        c=e['note'].strip()
        if '*/' in c: return None,'bad note'
        j=head(L,i);w=[];ln=''
        for x in re.split(r'\s+',c):
            if len(ln)+len(x)>108: w.append(ln);ln=''
            ln=(ln+' '+x).strip()
        w.append(ln);L[j:i]=['/* '+w[0]+(' */' if len(w)==1 else '')]+[' * '+x for x in w[1:-1]]+([' * '+w[-1]+' */'] if len(w)>1 else [])
    return '\n'.join(L),''
def one(z):
    a,e,d=z
    try: s,m=edit(a,e)
    except Exception as x: return a,False,repr(x)
    if s is None: return a,False,m
    p=f'{d}/{a}.c';open(p,'w',encoding='utf8',newline='\n').write(s)
    _,v,o=C.one((a,p,False))
    if v!=100: return a,False,'no longer the same code: '+o[-120:]
    open(P(a),'w',encoding='utf8',newline='\n').write(s);return a,True,''
if __name__=='__main__':
    A=sys.argv[1:]
    if A[0]=='list':
        for p in sorted(glob.glob('src_hand/8*.c')):
            a=os.path.basename(p)[:8]
            if A[1]<=a<A[2]:
                q=need(a)
                if q or '--all' in A: print(a,os.path.getsize(p),q)
    elif A[0]=='show':
        for a in A[1:]:
            s=rd(a);L=s.split('\n');i=start(s);print(f'===== {a}');print('\n'.join(L[head(L,i):] if i is not None else L))
    else:
        E=json.load(open(A[1],encoding='utf8'));d='build/work/notes/'+os.path.basename(A[1])[:-5];os.makedirs(d,exist_ok=True)
        with ProcessPoolExecutor(3) as ex: R=list(ex.map(one,[(a.upper(),e,d) for a,e in E.items() if os.path.exists(P(a.upper()))]))
        print('kept',sum(r[1] for r in R),'of',len(E))
        for r in R:
            if not r[1]: print(r[0],r[2])
