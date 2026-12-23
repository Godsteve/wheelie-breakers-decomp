"""Compile a C/C++ file with the original compiler and compare each function with the game.
usage: python tools/wb/match.py FILE [--mw Wii/1.1] [--flags "..."] [--all-versions] [-d FUNCTION]    (-d = show differences)
Functions are found by their name in config/RYOEA4/symbols.txt (plain C names or extern "C"), or by a comment  // ADDR 800XXXXX  before the function."""
import sys,os,re,struct,subprocess,json,shlex,tempfile
V='RYOEA4';BASE='-nodefaults -proc gekko -align powerpc -enum int -fp hardware -O4,p -inline auto -maxerrors 1 -nosyspath -RTTI off -Cpp_exceptions on -fp_contract on -str reuse -enc SJIS -i include -c'
D=open(f'orig/{V}/sys/main.dol','rb').read();U=lambda b,o:struct.unpack_from('>I',b,o)[0]
SEG=[(U(D,0x48+4*i),U(D,4*i),U(D,0x90+4*i)) for i in range(18) if U(D,0x90+4*i)]
def rd(a,n):
    for s,f,z in SEG:
        if s<=a<s+z: return D[f+a-s:f+a-s+n]
def syms():
    S={}
    for l in open(f'config/{V}/symbols.txt'):
        m=re.match(r'(\S+) = \.?\w+:0x(\w+); // type:(\w+)(?: size:0x(\w+))?',l)
        if m: S[m[1] if m[1] not in S else m[1]+'@'+m[2]]=(int(m[2],16),int(m[4] or '0',16))
    return S
def elf(p):
    b=open(p,'rb').read();sh=U(b,0x20);n,sx=struct.unpack_from('>HH',b,0x30);H=[struct.unpack_from('>10I',b,sh+40*i) for i in range(n)];nm=lambda o,q:b[q+o:b.index(b'\0',q+o)].decode('latin1')
    sy=next(h for h in H if h[1]==2);ss=H[sy[6]][4];S=[struct.unpack_from('>IIIBBH',b,sy[4]+16*i) for i in range(sy[5]//16)];N=[nm(s[0],ss) for s in S];R={}
    for h in H:
        if h[1]==4:
            for i in range(h[5]//12):
                o,inf,ad=struct.unpack_from('>IIi',b,h[4]+12*i);R.setdefault(h[7],{})[o]=(inf&255,N[inf>>8],ad,S[inf>>8])
    F={}
    for i,s in enumerate(S):
        if s[3]&15==2 and s[2] and s[5]<n: c=b[H[s[5]][4]+s[1]:H[s[5]][4]+s[1]+s[2]];F[N[i]]=(c,{o-s[1]:r for o,r in R.get(s[5],{}).items() if s[1]<=o<s[1]+s[2]})
    return F
MASK={1:0,4:0xffff0000,5:0xffff0000,6:0xffff0000,10:0xfc000003,11:0xffff0003,109:0xffe00000}
def cmpf(c,R,a,z):
    t=rd(a,z);n=max(len(c),len(t))//4;bad=[]
    for i in range(n):
        x=U(c,4*i) if 4*i<len(c) else None;y=U(t,4*i) if 4*i<len(t) else None;m=0xffffffff
        for o in(4*i,4*i+2):
            if o in R: m&=MASK.get(R[o][0],0xffffffff)
        if x is None or y is None or (x&m)!=(y&m): bad.append(i)
    return bad,n
def comp(src,mw,flags):
    o=os.path.join(tempfile.gettempdir(),f'm_{os.getpid()}_{mw.replace("/","_")}.o')
    try: r=subprocess.run([os.path.abspath(f'build/compilers/{mw}/mwcceppc.exe'),*shlex.split(flags),'-o',o,src],capture_output=True,text=True,errors='replace',timeout=45)
    except subprocess.TimeoutExpired: print('TIMEOUT',src,flush=True);return None,'timeout'
    if r.returncode or not os.path.exists(o): return None,(r.stdout+r.stderr)[:700]
    f=elf(o);os.remove(o);return f,(r.stdout+r.stderr)[:300]
def targets(src):
    t=open(src,encoding='utf8').read();T={}
    for m in re.finditer(r'//\s*ADDR\s+(?:0x)?([0-9A-Fa-f]{8})[^\n]*\n[^;{]*?([\w:~]+)\s*\(',t): T[m[2].split('::')[-1]]=int(m[1],16)
    return T
def find(name,S,T):
    if name in T: return T[name]
    if name in S: return S[name][0]
    q=re.match(r'(\w+?)__',name)
    return T.get(q[1]) if q else None
def check(src,mw,flags,S,show=None):
    F,e=comp(src,mw,flags)
    if F is None: return None,e
    A={v[0]:v[1] for v in S.values() if v[1]};T=targets(src);R=[]
    for n,(c,r) in F.items():
        a=find(n,S,T)
        if a is None: continue
        bad,k=cmpf(c,r,a,A.get(a,len(c)));R.append((n,'%08X'%a,k-len(bad),k))
        if show and show in n:
            import capstone as C
            md=C.Cs(C.CS_ARCH_PPC,C.CS_MODE_32|C.CS_MODE_BIG_ENDIAN);md.skipdata=True;t=rd(a,A.get(a,len(c)))
            L=[f'{i.mnemonic} {i.op_str}' for i in md.disasm(t,a)];M=[f'{i.mnemonic} {i.op_str}' for i in md.disasm(c,a)]
            for i in range(k): print('%s %08X  %-38s %s'%('*' if i in bad else ' ',a+4*i,L[i] if i<len(L) else '',M[i] if i<len(M) else ''))
    return R,e
if __name__=='__main__':
    a=sys.argv[1:];g=lambda k,d:a[a.index(k)+1] if k in a else d
    fl=BASE+' '+g('--flags','');S=syms()
    if '--all-versions' in a:
        for d in('GC','Wii'):
            for v in sorted(os.listdir('build/compilers/'+d)):
                if not os.path.exists(f'build/compilers/{d}/{v}/mwcceppc.exe'): continue
                R,e=check(a[0],f'{d}/{v}',fl,S);print('%-14s'%f'{d}/{v}',' '.join(f'{x[2]}/{x[3]}' for x in R) if R is not None else 'error '+' '.join(e.split())[:120])
    else:
        R,e=check(a[0],g('--mw','Wii/1.1'),fl,S,g('-d',None))
        if e.strip(): print(e)
        for x in R or []: print('OK  ' if x[2]==x[3] else 'diff',x[1],x[0],f'{x[2]}/{x[3]}')
