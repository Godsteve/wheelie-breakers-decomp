"""Rebuild main.dol from the split assembly without the original linker, and compare it with the original.
Every .s file is assembled with GNU as; each section is placed at the address written in its .s file; relocations are applied here.
usage: python tools/wb/verify_split.py"""
import os,re,struct,subprocess,sys,glob
from concurrent.futures import ThreadPoolExecutor
V='RYOEA4';A=f'build/{V}/asm';O=f'build/{V}/check';os.makedirs(O,exist_ok=True)
S=sorted(glob.glob(A+'/**/*.s',recursive=True))
def obj(s): return O+'/'+os.path.relpath(s,A).replace(os.sep,'_')[:-2]+'.o'
def asm(s):
    o=obj(s)
    if os.path.exists(o) and os.path.getmtime(o)>os.path.getmtime(s): return None
    r=subprocess.run([os.path.abspath('build/binutils/powerpc-eabi-as.exe'),'-mgekko','--strip-local-absolute','-Iinclude',f'-Ibuild/{V}/include','--defsym','BUILD_VERSION=0','-o',o,s],capture_output=True,text=True)
    return (s,r.stderr[:300]) if r.returncode else None
with ThreadPoolExecutor(6) as ex: bad=[x for x in ex.map(asm,S) if x]
print('assembled',len(S)-len(bad),'of',len(S),bad[:3])
D=open(f'orig/{V}/sys/main.dol','rb').read();U=lambda b,o:struct.unpack_from('>I',b,o)[0]
segs=[(U(D,0x48+4*i),U(D,4*i),U(D,0x90+4*i)) for i in range(18) if U(D,0x90+4*i)]
img={}; glob_={}; objs=[]
SDA={'r13':None}
for s in S:
    b=open(obj(s),'rb').read();sh=U(b,0x20);n,sx=struct.unpack_from('>HH',b,0x30)
    H=[struct.unpack_from('>10I',b,sh+40*i) for i in range(n)];st=H[sx][4];nm=lambda o,p:b[p+o:b.index(b'\0',p+o)].decode()
    ad={}
    for m in re.finditer(r'^# (?:\S+:0x0 \| )?0x([0-9A-F]{8})\.\.0x[0-9A-F]{8} \| size.*\n(?:\.section ([^,\s]+)|\.(text|data|bss|rodata|sdata2?|sbss2?|init|ctors|dtors))',open(s,encoding='utf8').read(),re.M): ad.setdefault((m[2] or '.'+m[3]).strip('"'),[]).append(int(m[1],16))
    base={}
    for i,h in enumerate(H):
        q=nm(h[0],st)
        if h[5] and h[2]&2 and h[1] in(1,8):
            if q in ad: base[i]=ad[q].pop(0)
            else: print('no address',s,q)
    symh=next((h for h in H if h[1]==2),None);sy=[]
    if symh:
        ss=H[symh[6]][4]
        for i in range(symh[5]//16):
            a,v,z,inf,_,x=struct.unpack_from('>IIIBBH',b,symh[4]+16*i);name=nm(a,ss);ab=v+base[x] if x in base else (v if x==0xfff1 else None);sy.append((name,ab))
            if ab is not None and inf>>4: glob_[name]=ab
    objs.append((s,b,H,base,sy))
un=set();rt={};mis=0;cov=0;firsts=[]
sda=glob_.get('_SDA_BASE_');sda2=glob_.get('_SDA2_BASE_')
# Symbols that the linker makes itself (formulas from ldscript.lcf; section addresses from splits/dtk).
end=0x803B6680+0x20;al=lambda v,a:(v+a-1)&-a
se=end;sa=al(se+0x10000,8);da=sa+0x2000
glob_.setdefault('_stack_end',se);glob_.setdefault('_stack_addr',sa);glob_.setdefault('_db_stack_end',sa);glob_.setdefault('_db_stack_addr',da);glob_.setdefault('__ArenaLo',al(da,32));glob_.setdefault('__ArenaHi',0x81700000)
sda,sda2=0x803B1180+0x8000,0x803B2980+0x8000
glob_.setdefault('_rom_copy_info',0x80006420);glob_.setdefault('_bss_init_info',0x800064A4);glob_.setdefault('_eti_init_info',0x80013228)
glob_.setdefault('_SDA_BASE_',sda);glob_.setdefault('_SDA2_BASE_',sda2);glob_.setdefault('_ctors',0x802433C0);glob_.setdefault('_dtors',0x80243480)
for s,b,H,base,sy in objs:
    data={i:bytearray(b[H[i][4]:H[i][4]+H[i][5]]) for i in base if H[i][1]==1}
    for h in H:
        if h[1]!=4 or h[7] not in data: continue
        q=data[h[7]]
        for i in range(h[5]//12):
            o,inf,ad=struct.unpack_from('>IIi',b,h[4]+12*i);name,v=sy[inf>>8];t=inf&255;rt[t]=rt.get(t,0)+1
            if v is None: v=glob_.get(name)
            if v is None: un.add(name);continue
            v=(v+ad)&0xffffffff;pc=base[h[7]]+o
            if t==1: struct.pack_into('>I',q,o,v)
            elif t==4: struct.pack_into('>H',q,o,v&0xffff)
            elif t==5: struct.pack_into('>H',q,o,v>>16)
            elif t==6: struct.pack_into('>H',q,o,((v+0x8000)>>16)&0xffff)
            elif t==10: struct.pack_into('>I',q,o,(U(q,o)&0xfc000003)|((v-pc)&0x3fffffc))
            elif t==11: struct.pack_into('>I',q,o,(U(q,o)&0xffff0003)|((v-pc)&0xfffc))
            elif t==109:
                r=13 if 0x803B1180<=v<0x803B2980 else 2 if v>=0x803B2980 else 0
                struct.pack_into('>I',q,o,(U(q,o)&0xffe00000)|(r<<16)|((v-(sda if r==13 else sda2 if r==2 else 0))&0xffff))
            else: un.add(f'type{t}')
    for i,q in data.items():
        for a,f,z in segs:
            if a<=base[i]<a+z:
                w=D[f+base[i]-a:f+base[i]-a+len(q)];cov+=len(q);d=[j for j in range(len(q)) if j>=len(w) or w[j]!=q[j]]
                if d: mis+=len(d);firsts.append((s,hex(base[i]+d[0]),len(d)))
                break
        else: print('outside',s,hex(base[i]))
print('bytes rebuilt',cov,'of',sum(z for *_,z in segs),'different',mis,firsts[:6]);print('ALL BYTES EQUAL' if not mis else 'MISMATCH');print('unresolved',len(un),list(un)[:8],'reloc types',rt)
