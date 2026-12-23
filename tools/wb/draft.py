"""Decompile every function with names and types, compile the result with the original compiler and score it.
usage: python tools/wb/draft.py gen|typed|score [region ...]
 gen    first pass without types     -> build/RYOEA4/m2c/ADDR.c
 typed  second pass with types       -> build/RYOEA4/m2c_typed/ADDR.c   (context: include/wb/REGION_ctx.h)
 score  compile both passes, compare -> build/work/score.json"""
import os,re,sys,glob,json,io,time,contextlib,collections,csv,difflib
from concurrent.futures import ProcessPoolExecutor
sys.path[:0]=['tools/wb'];import match as M
from m2c_all import prep
V='RYOEA4';A=f'build/{V}/asm';O1=f'build/{V}/m2c';O2=f'build/{V}/m2c_typed'
REG=[('engine',0x80013260,0x80040000),('race1',0x80040000,0x80078000),('race2',0x80078000,0x800A0000),('story',0x800A0000,0x800C8000),('menu',0x800C8000,0x80124C00),('sdk',0x80124C00,0x80184000),('libs',0x80184000,0x80243400),('sdk',0x80000000,0x80013260)]
region=lambda a:next(r for r,s,e in REG if s<=a<e)
def scan():
    F={};D={}
    for s in glob.glob(A+'/**/*.s',recursive=True):
        t=open(s,encoding='utf8').read()
        for m in re.finditer(r'^\.fn (\S+|"[^"]+"), \w+\n((?:.*\n)*?)\.endfn',t,re.M):
            a=re.search(r'/\* ([0-9A-F]{8}) ',m[2])
            if a: F[a[1]]=(m[1].strip('"'),m[1],m[2])
        for q in re.split(r'^(?:\.section )?(?=\.(?:data|rodata|sdata2?|s?bss2?)\b)',t,flags=re.M)[1:] if 'text' not in os.path.basename(s) else []:
            sec=re.match(r'(\.\w+)',q)[1]
            if sec not in('.sdata2','.rodata','.data','.sdata'): continue
            for m in re.finditer(r'^\.obj (\S+|"[^"]+"), \w+\n((?:.*\n)*?)\.endobj.*',q,re.M):
                b=m[2]
                if m[1].strip('"').startswith('jumptable_') or re.search(r'^\s+\.4byte \.L|^\s+\.rel ',b,re.M): D[m[1].strip('"')]=('.data',m[0])
                elif sec=='.sdata2' and re.match(r'\s+\.(float|double) \S+\n$',b): D[m[1].strip('"')]=('.rodata',m[0])
                elif re.match(r'\s+\.string ".*"\n$',b): D[m[1].strip('"')]=('.rodata' if sec in('.sdata2','.rodata') else '.data',m[0])
    W=[]
    for a,(n,q,b) in sorted(F.items()):
        w={x.strip('"') for x in re.findall(r'("[^"]+"|[A-Za-z_@$][\w$]*)@(?:ha|l|h|sda21)',b)}&D.keys();d=''.join(f'{D[x][0]}\n.balign 8\n{D[x][1]}\n' for x in sorted(w))
        p=prep(n,b)
        W.append((a,n,'.text\n.balign 4\n.fn '+q+', global\n'+p+'.endfn '+q+'\n'+d))
    return W
def run(z):
    sys.path[:0]=['build/m2c','build/py'];sys.setrecursionlimit(20000)
    import m2c.main as X
    if not hasattr(X,'_tm'):
        X._tm={};orig=X.build_typemap
        def cached(paths,arch,use_cache):
            k=tuple(map(str,paths))
            if k not in X._tm: X._tm[k]=orig(paths,arch,use_cache=False)
            return X._tm[k]
        X.build_typemap=cached
    out=[]
    for ad,n,t,ctx,O in z:
        p=f'{O}/_in_{ad}.s';open(p,'w',encoding='utf8').write(t);o=io.StringIO();e=io.StringIO()
        try:
            with contextlib.redirect_stdout(o),contextlib.redirect_stderr(e): X.run(X.parse_flags(['-t','ppc-mwcc-c','--globals=used','--valid-syntax']+(['--context',ctx] if ctx else [])+[p]))
        except SystemExit: pass
        except Exception as x: e.write(repr(x))
        os.remove(p);s=o.getvalue();open(f'{O}/{ad}.c','w',encoding='utf8').write(s or '/* m2c failed: '+e.getvalue()[-400:]+' */\n')
        m=re.search(r'Decompilation failure[^\n]*\n(.*?)\*/',s,re.S);out.append((ad,n,' '.join(m[1].split())[:200] if m else '' if s else 'crash '+e.getvalue()[-160:],s.count('M2C_ERROR')))
    return out
def proto(ad,n,structs):
    try: s=open(f'{O1}/{ad}.c',encoding='utf8').read()
    except OSError: return None
    m=re.search(r'^([\w][\w \*]*?)\b'+re.escape(n)+r'\(([^;{]*)\) \{',s,re.M)
    if not m or not re.fullmatch(r'\w+',n): return None
    r=m[1].strip().replace('M2C_UNK','s32');a=[x.strip() for x in m[2].split(',')]
    if a!=['void'] and a!=['']:                                # registers the function ignores still count as parameters
        q=[];k=0
        for x in a:
            i=re.search(r'\barg(\d+)$',x)
            if i:
                while k<int(i[1]) and k<8: q.append(f's32 arg{k}');k+=1
                k+=1
            q.append(x)
        a=q
    cls=next((n[:i] for i in range(len(n),0,-1) if n[i:i+1]=='_' and n[:i] in structs),None)
    if r=='void' and n in USED: r=USED[n].most_common(1)[0][0]
    if cls and a and re.match(r'(void \*|s32 |M2C_UNK )arg0$',a[0]): a[0]=f'{cls} *self'
    if cls and n.endswith('_ctor') and r in('void *','s32'): r=cls+' *'
    return f"{r} {n}({', '.join(a)});".replace('M2C_UNK','s32')
USED={}
def callers():
    for p in glob.glob(O1+'/8*.c'):
        for m in re.finditer(r'^([\w][\w \*]*?)\b(\w+)\(.*\);\s+/\* (?:extern|static) \*/',open(p,encoding='utf8').read(),re.M):
            t=m[1].strip()
            if t not in('M2C_UNK','void'): USED.setdefault(m[2],collections.Counter())[t]+=1
def contexts(W):
    callers()
    os.makedirs('include/wb',exist_ok=True);mw={'...'}
    for reg in dict.fromkeys(r for r,_,_ in REG):
        h=open(f'docs/structs/{reg}.h',encoding='utf8').read();structs=set(re.findall(r'^\}\s*(\w+);',h,re.M))|set(re.findall(r'^typedef struct (\w+)',h,re.M))
        declared=set(re.findall(r'\b(\w+)\s*\([^)]*\)\s*;',h));P=[]
        for a,n,_ in W:
            if n in declared: continue
            q=proto(a,n,structs)
            if q: P.append(q)
        ty='typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;\n'
        h2=re.sub(r'^\s*#.*$','',h,flags=re.M);open(f'build/work/{reg}_ctx.h','w',encoding='utf8').write(ty+h2+'\n/*PROTOTYPES*/\n'+'\n'.join(P)+'\n')
        open(f'include/wb/{reg}.h','w',encoding='utf8').write('#include "types.h"\n#include "m2c_macros.h"\n'+h);print(reg,'structs',len(structs),'prototypes',len(P))
FL='-gccext on -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions on -O4,p -inline off -use_lmw_stmw on -maxerrors 5 -nosyspath -RTTI off -fp_contract on -str reuse -enc SJIS -w off -i include -lang=c -c'
def extra(s):                                                # a file asks for its own settings in a comment: /* wb-flags: -ipa file */
    m=re.search(r'/\* wb-flags: ([^*\n]+?) *\*/',s);return m[1].split() if m else []
def flags(s):
    f=' '.join([FL,*extra(s)]);f=f.replace('-lang=c ','',1) if '-lang=c++' in f else f
    return f.replace('-gccext on ','').replace('-enc SJIS ','') if 'GC/2' in cc(s) else f      # options the older compiler does not know
def cc(s):                                                   # and for its own compiler version: /* wb-cc: GC/3.0a5 */ (library functions only)
    m=re.search(r'/\* wb-cc: (\S+) *\*/',s);return m[1] if m else 'GC/3.0a5.2'
def words(c,R):
    w=[]
    for i in range(0,len(c)//4*4,4):
        m=0xffffffff
        for o in(i,i+2):
            if o in R: m&=M.MASK.get(R[o][0],0xffffffff)
        w.append((M.U(c,i),m))
    return w
def score(z):
    out=[]
    for ad,n,size,reg in z:
        best=None
        for k,O,inc in(('typed',O2,reg),('plain',O1,None)):
            p=f'{O}/{ad}.c'
            if not os.path.exists(p): continue
            s=open(p,encoding='utf8').read()
            if 'Decompilation failure' in s or not s.strip() or s.startswith('/* m2c failed'): q=(0,k,'no C');best=best or q;continue
            hd='#include "wb/%s.h"\n'%inc if inc else '#include "types.h"\n#include "m2c_macros.h"\n'
            if inc:   # prototypes of called functions
                ca=set(re.findall(r'\b([A-Za-z_]\w*)\(',s));hd+='\n'.join(CTX[inc][c] for c in ca if c in CTX[inc] and c!=n)+'\n'
            t=f'build/work/_s_{os.getpid()}.c';open(t,'w',encoding='utf8').write(hd+s);F,e=M.comp(t,'GC/3.0a5.2',FL)
            if not F: q=(0,k,' '.join(e.split())[-160:]);best=best if best and best[0]>0 else q;continue
            f=F.get(n) or list(F.values())[0];T=M.rd(int(ad,16),size);W=words(*f);Y=[M.U(T,i) for i in range(0,size,4)]
            if len(W)==len(Y) and all((x&m)==(y&m) for (x,m),y in zip(W,Y)): q=(100,k,'')
            else: q=(min(99.9,round(100*difflib.SequenceMatcher(None,[x>>16&0xffff if m!=0xfc000003 else 0x4800 for x,m in W],[y>>16&0xffff if y>>26!=18 else 0x4800 for y in Y],autojunk=False).ratio(),1)),k,'')
            if best is None or q[0]>best[0]: best=q
            if q[0]==100: break
        out.append((ad,n,size,reg)+(best or(0,'','none')))
    return out
CTX={}
def load():
    for r in dict.fromkeys(r for r,_,_ in REG):
        CTX[r]={m[1]:l for l in open(f'build/work/{r}_ctx.h',encoding='utf8') if (m:=re.match(r'[\w \*]+?\b(\w+)\(.*\);$',l))}
def pool(f,W,n=13,init=None,k=24):
    C=[W[i::max(1,len(W)//k)] for i in range(max(1,len(W)//k))]
    with ProcessPoolExecutor(n,initializer=init) as ex: return [y for x in ex.map(f,C) for y in x]
if __name__=='__main__':
    t=time.time();cmd=sys.argv[1];only=sys.argv[2:];os.makedirs(O1,exist_ok=True);os.makedirs(O2,exist_ok=True)
    if cmd in('gen','typed'):
        W=scan()
        if cmd=='typed': contexts(W)
        W=[w for w in W if not only or region(int(w[0],16)) in only]
        if cmd=='typed':
            load();by=collections.defaultdict(list);C=[]
            for w in W: by[region(int(w[0],16))].append(w)
            for r,l in by.items():
                C0=open(f'build/work/{r}_ctx.h',encoding='utf8').read().split('/*PROTOTYPES*/')[0]
                for i in range(0,len(l),30):
                    g=l[i:i+30];u=set(re.findall(r'[A-Za-z_]\w*',' '.join(x[2] for x in g)))&CTX[r].keys();p=f'build/work/_c_{r}_{i}.h'
                    open(p,'w',encoding='utf8').write(C0+''.join(CTX[r][n] for n in sorted(u)));C.append([(a,n,x,p,O2) for a,n,x in g])
            with ProcessPoolExecutor(13) as ex: R=[y for x in ex.map(run,C) for y in x]
            for p in glob.glob('build/work/_c_*.h'): os.remove(p)
        else: R=pool(run,[(a,n,x,None,O1) for a,n,x in W])
        print(cmd,len(R),'failed',sum(bool(r[2]) for r in R),'untranslated',sum(bool(r[3]) for r in R),collections.Counter(re.sub(r'\S*\d\S*','X',r[2])[:90] for r in R if r[2]).most_common(5))
    else:
        S=[(('%08X'%a),n.split('@80')[0] if '@80' in n else n,z,region(a)) for n,(a,z) in M.syms().items() if z and (0x80013260<=a<0x802433AC)]
        S=[s for s in S if not only or s[3] in only];R=pool(score,S,12,load);json.dump(R,open('build/work/score.json' if not only else 'build/work/score_part.json','w'))
        for r in dict.fromkeys(s[3] for s in S):
            q=[x for x in R if x[3]==r];print(r,'functions',len(q),'exact',sum(x[4]==100 for x in q),'bytes %d/%d'%(sum(x[2] for x in q if x[4]==100),sum(x[2] for x in q)),'>=90%',sum(90<=x[4]<100 for x in q),'no result',sum(x[4]==0 for x in q),'typed best',sum(x[5]=='typed' and x[4]==100 for x in q))
        print(collections.Counter(re.sub(r"'[^']*'|\d+",'X',x[6])[-90:] for x in R if x[6]).most_common(12))
    print('seconds',round(time.time()-t))
