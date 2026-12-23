"""Workbench for matching one function by hand.
 python tools/wb/try.py start ADDR      write the best draft to build/work/try/ADDR.c and show the original assembly
 python tools/wb/try.py ADDR [-q]       compile build/work/try/ADDR.c, compare; -q = only the score. A full match is saved to src_hand/ADDR.c
 python tools/wb/try.py ADDR -c [-q]    the same, but the function stands behind solved neighbours from its real file (the compiler's choices can depend on them)
 python tools/wb/try.py list REGION [MIN MAX] [SIZE]   open functions with a draft score between MIN and MAX percent, up to SIZE bytes
The file holds one function plus any declarations it needs. include/wb/REGION.h and the prototypes of called functions are added for you;
a declaration you write yourself for a called function replaces the automatic one."""
import sys,os,re,json,difflib,tempfile,shutil
sys.path[:0]=['tools/wb'];import match as M,draft as D,strict as T
A=sys.argv[1:];SC={x[0]:x for x in json.load(open('build/work/score.json'))};W='build/work/try';os.makedirs(W,exist_ok=True)
def dis(b,ad):
    import capstone as C
    md=C.Cs(C.CS_ARCH_PPC,C.CS_MODE_32|C.CS_MODE_BIG_ENDIAN|C.CS_MODE_PS);md.skipdata=True;return [f'{i.mnemonic:8}{i.op_str}' for i in md.disasm(b,ad)]
PRE={}
def prefixes(ad):
    """texts with the 1, 3, 8, ... solved functions that stand in front of ADDR in its file; kept in build/work/ctx"""
    if ad in PRE: return PRE[ad]
    d='build/work/ctx';os.makedirs(d,exist_ok=True);import make_src as B;f,g,l=next(u for u in B.units if any(r['address']==ad for r in u[2]));i=next(i for i,r in enumerate(l) if r['address']==ad);out=[]
    for k in(1,2,3,5,8,16,40,400):
        if k//2>i and k>1: break
        L=l[max(0,i-k):i];q=f'{d}/{ad}_{k}.c'
        if not L: break
        if not os.path.exists(q):
            off={r['address'] for r in L if re.search('wb-flags|wb-cc|nw4r_vec3',open(h,encoding='utf8').read() if os.path.exists(h:=f"src_hand/{r['address']}.c") else '')};w=''
            for _ in range(25):
                w=B.unit(f,g,L,off)[0];p=f'{d}/_{ad}_{k}_{os.getpid()}.c';open(p,'w',encoding='utf8').write(w);F,e=M.comp(p,'GC/3.0a5.2',D.FL);os.remove(p)
                if F is not None: break
                z=int((re.findall(r'^#\s+(\d+):',e,re.M) or [0])[0]);x=next((m[1] for y in reversed(w.split('\n')[:z]) if (m:=re.match(r'/\* ([0-9A-F]{8}) size',y))),None);r=[r['address'] for r in L if r['address'] not in off]
                if not r: break
                off.add(x if x in r else r[0])
            w=re.sub(r'^#include[^\n]*\n','',re.sub(r'^/\*(?:(?!\*/).)*\*/\n#if 0.*?\n#endif\n','',w,flags=re.M|re.S),flags=re.M);open(q,'w',encoding='utf8').write(w)
        w=open(q,encoding='utf8').read()
        if w not in out: out.append(w)
    PRE[ad]=out;return out
def attempt(ad,quiet=False,save=True,ctx=None):
    """ctx=True: try all prefixes, best result counts; ctx=text: use this prefix"""
    s=open(f'{W}/{ad}.c',encoding='utf8').read()
    if ctx is None and 'wb-in-file' in s: ctx=True
    if ctx is None and os.environ.get('WB_CTX'): q=prefixes(ad);ctx=q[min(int(os.environ['WB_CTX']),len(q)-1)]      # WB_CTX=0..: number of the prefix, for permute.py
    if ctx is True:
        import io,contextlib
        best=(-1,'','')
        for i,w in enumerate(prefixes(ad)):
            o=io.StringIO()
            with contextlib.redirect_stdout(o): v=attempt(ad,quiet,save,w)
            if v>best[0]: best=(v,o.getvalue(),i)
            if v==100: break
        print(best[1]+f'(context {best[2]} of {len(PRE[ad])})');return best[0]
    ctx=ctx or ''
    S=T.names();n=next(k for k,v in S.items() if v[0]==int(ad,16) and v[1]);z=S[n][1];g=D.region(int(ad,16));D.load()
    sin=n.startswith('__sinit_')                                          # the compiler names static initialisers after the file; ours is a temporary one
    hd=f'#include "wb/{g}.h"\n';own=set(re.findall(r'\b(\w+)\s*\([^;{]*\)\s*;',s));ca=set(re.findall(r'\b([A-Za-z_]\w*)\s*\(',s))
    hd+='\n'.join(D.CTX[g][c].strip() for c in sorted(ca) if c in D.CTX[g] and c!=n and not re.search(r'^\s*(?:extern )?(?:"C" )?[\w \*]+\b%s\s*\([^;{=]*\)\s*;'%c,s,re.M))+'\n'
    if ctx: hd=''.join(q+'\n' for q in hd.split('\n') if q.startswith('#include') or not re.search(r'\b(%s)\s*\('%'|'.join(set(re.findall(r'\b(\w+)\s*\(',ctx)) or {'~'}),q))+ctx
    hd+='\n#line 1\n'
    p=f'{W}/_{ad}_{os.getpid()}.c';open(p,'w',encoding='utf8').write(hd+s);o=p[:-2]+'.o'
    import subprocess,shlex
    r=subprocess.run([os.path.abspath(f'build/compilers/{D.cc(s)}/mwcceppc.exe'),*shlex.split(D.flags(s)),'-o',o,p],capture_output=True,text=True,errors='replace');os.remove(p)
    if not os.path.exists(o): print((r.stdout+r.stderr)[:1500]);return 0
    F=M.elf(o);sec=T.sections(o);os.remove(o)
    if sin: F={n if k.startswith('__sinit_') else k:v for k,v in F.items()}
    if n not in F: print('function name must be',n,'found',list(F));return 0
    c,R=F[n];t=M.rd(int(ad,16),z);bad,k=M.cmpf(c,R,int(ad,16),z);x=D.words(c,R);y=[M.U(t,i) for i in range(0,z,4)]
    a=[v&m for v,m in x];b=[v if i>=len(x) or a[i:i+1]!=[v&x[i][1]] else v&x[i][1] for i,v in enumerate(y)]
    key=lambda v,m=0xffffffff:(v>>26,v&m&0x3ffffff if v>>26!=18 else 0)
    X=[key(v,m if m!=0xfc000003 else 0) if m==0xffffffff or m==0xfc000003 else (v>>16,'r') for v,m in x];rel={i for i,(v,m) in enumerate(x) if m!=0xffffffff}
    Y=[key(v) for v in y]
    if bad==[]:
        w=T.wrong(c,R,int(ad,16),S,sec)
        if w: print('all instructions match, but wrong targets or constants:',w);return 99
        print(f'{ad} {n}: EXACT MATCH ({z} bytes)')
        if save: open(f'src_hand/{ad}.c','w',encoding='utf8',newline='\n').write(('/* wb-in-file: only the same behind its real neighbours */\n' if ctx and 'wb-in-file' not in s else '')+s)
        return 100
    P=dis(t,int(ad,16));Q=dis(c,int(ad,16))
    norm=lambda q,i,mine:re.sub(r'0x[0-9a-f]+$|-?\d+\(r\d+\)$','~',q) if mine and i in rel else q
    Pn=[re.sub(r'(bl?\s+)0x\w+',r'\1~',q) for q in P];Qn=[re.sub(r'(bl?\s+)0x\w+',r'\1~',q) for q in Q]
    # relocated operands of our build are zero: copy the original's when only the operand differs
    sm=difflib.SequenceMatcher(None,[q.split()[0] for q in Pn],[q.split()[0] for q in Qn],autojunk=False)
    print(f'{ad} {n}: {k-len(bad)}/{k} words in place, size {z} (original) / {len(c)} (ours), similarity {100*difflib.SequenceMatcher(None,Pn,Qn,autojunk=False).ratio():.1f}%')
    if not quiet:
        print('  original'.ljust(52)+'ours')
        for op,i1,i2,j1,j2 in sm.get_opcodes():
            for i in range(max(i2-i1,j2-j1)):
                l=P[i1+i] if i1+i<i2 else '';q=Q[j1+i] if j1+i<j2 else ''
                same=l==q or (op=='equal' and (j1+i) in rel and l.split()[:1]==q.split()[:1]) or (op=='equal' and re.sub(r'0x\w+$','',l)==re.sub(r'0x\w+$','',q) and l.startswith('b'))
                print(('  ' if same else '* ')+(f'{int(ad,16)+4*(i1+i):08X} {l}' if l else '').ljust(50)+q)
    return 99*(k-len(bad))/k
if __name__=='__main__':
    if A[0]=='list':
        lo,hi=(float(A[2]),float(A[3])) if len(A)>3 else (60,100);mx=int(A[4]) if len(A)>4 else 1<<30
        for x in sorted((x for x in SC.values() if x[3]==A[1] and lo<=x[4]<hi and x[2]<=mx and not os.path.exists(f'src_hand/{x[0]}.c')),key=lambda x:-x[4]): print(x[0],x[2],x[4],x[1],x[6][-60:])
    elif A[0]=='start':
        ad=A[1].upper();x=SC[ad];src=(D.O2 if x[5]!='plain' else D.O1)+f'/{ad}.c'
        if not os.path.exists(f'{W}/{ad}.c'): shutil.copy(src,f'{W}/{ad}.c')
        print(open(f'{W}/{ad}.c',encoding='utf8').read());attempt(ad)
    else: attempt(A[0].upper(),'-q' in A,ctx='-c' in A or None)
