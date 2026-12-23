"""Make a test copy of main.dol that counts its own calls. The project's main.dol is not changed.
Every game function first jumps to a small stub that keeps, per function (64 bytes at REC + 64*i):
  +0 calls, +4 first caller, +8 first r3-r8, +32 last caller, +36 last r3-r8, +60 switch: 0 = run, N = return N-1 at once
usage: python tools/wb/dolphin/instrument.py OUT.dol     also writes OUT.dol.json (list of function addresses)"""
import sys,struct,json
sys.path[:0]=['tools/wb'];import match as M
LO=0x803C6800;ARENA=0x80126DB0;ARENA_CALL=0x80125AA4
def rel(w,a,b):
    """instruction w from address a, moved to b"""
    op=w>>26
    if op==18 and not w&2: d=((w&0x3fffffc)^0x2000000)-0x2000000;n=a+d-b;assert abs(n)<1<<25;return w&0xfc000003|n&0x3fffffc
    if op==16 and not w&2: d=((w&0xfffc)^0x8000)-0x8000;n=a+d-b;assert abs(n)<1<<15,'far bc';return w&0xffff0003|n&0xfffc
    return w
def br(a,b,l=0): return 0x48000000|(b-a)&0x3fffffc|l
def build(out,lo=0x80013260,hi=0x80124C00):
    d=bytearray(open('orig/RYOEA4/sys/main.dol','rb').read());H=list(struct.unpack('>57I',d[:228]));Y=M.syms()
    def off(a):
        for i in range(18):
            if H[36+i] and H[18+i]<=a<H[18+i]+H[36+i]: return H[i]+a-H[18+i]
    rd=lambda a:struct.unpack('>I',d[off(a):off(a)+4])[0]
    F=[];skip=[]
    for n,(a,z) in sorted(Y.items(),key=lambda x:x[1]):
        if not z or not lo<=a<hi: continue
        back=False
        for p in range(a,a+z,4):                                     # a loop to the first instruction would run the stub with live registers
            w=rd(p);op=w>>26
            if op==18 and not w&3 and p+(((w&0x3fffffc)^0x2000000)-0x2000000)==a or op==16 and p+(((w&0xfffc)^0x8000)-0x8000)==a: back=True
        (skip if back else F).append(a)
    REC=LO;CODE=REC+64*len(F);c=[];patch=[]
    for i,a in enumerate(F):
        r=REC+64*i;w=rd(a);s=[0x3D800000|r>>16,0x618C0000|r&0xffff,0x816C0000,0x396B0001,0x916C0000,0x2C0B0001,0x7C0802A6,0x40820000|8*4]
        s+=[0x900C0004]+[0x900C0000|((3+k)<<21)|8+4*k for k in range(6)]
        s+=[0x900C0020]+[0x900C0000|((3+k)<<21)|36+4*k for k in range(6)]
        s+=[0x816C003C,0x2C0B0000,0x41820000|12,0x386BFFFF,0x4E800020]      # lwz r11,60(r12); cmpwi; beq run; subi r3,r11,1; blr
        b=CODE+4*len(c);patch.append((a,b));s.append(rel(w,a,b+4*len(s)));s.append(br(b+4*len(s),a+4));c+=s
    shim=CODE+4*len(c);END=shim+16+31&~31;c+=[0x3C600000|END>>16,0x60630000|END&0xffff,br(shim+8,ARENA),0]
    for a,b in patch: o=off(a);d[o:o+4]=struct.pack('>I',br(a,b))
    o=off(ARENA_CALL);assert rd(ARENA_CALL)==br(ARENA_CALL,ARENA,1);d[o:o+4]=struct.pack('>I',br(ARENA_CALL,shim,1))
    def sec(i,a,b):
        while len(d)&31: d.append(0)
        b=bytes(b)+bytes(-len(b)&31);H[i]=len(d);H[18+i]=a;H[36+i]=len(b);d.extend(b)
    assert not H[36+2] and not H[36+15];sec(2,CODE,struct.pack('>%dI'%len(c),*c));sec(15,REC,bytes(64*len(F)))
    d[:228]=struct.pack('>57I',*H);open(out,'wb').write(d);json.dump({'rec':REC,'end':END,'funcs':F,'skipped':skip},open(out+'.json','w'))
    print('functions',len(F),'left out',len(skip),'extra memory %d KB'%((END-LO)//1024))
if __name__=='__main__': build(sys.argv[1])
