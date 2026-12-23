"""Second check for matched functions: every call, variable and constant must point to the right place.
usage: python tools/wb/strict.py            checks all files in config/RYOEA4/game.json (compiled objects in build/RYOEA4/src)"""
import sys,json,struct,collections,re
sys.path[:0]=['tools/wb'];import match as M
SDA={13:0x803B9180,2:0x803BA980}
class Sections(list): rel={}
def sections(p):
    """contents of every section; .rel = {(section, offset): (name, section, value, addend)} for pointers inside the data"""
    b=open(p,'rb').read();sh=M.U(b,0x20);n=struct.unpack_from('>H',b,0x30)[0];H=[struct.unpack_from('>10I',b,sh+40*i) for i in range(n)];X=Sections(h[1]!=8 and b[h[4]:h[4]+h[5]] or b'' for h in H);X.rel={}
    for h in H:
        if h[1]!=4 or H[h[7]][2]&4: continue                      # only relocations of data sections
        y=H[h[6]];st=H[y[6]][4]
        for i in range(h[4],h[4]+h[5],12):
            o,inf,add=struct.unpack_from('>IIi',b,i);q=y[4]+16*(inf>>8);nm,v,z=struct.unpack_from('>III',b,q);X.rel[h[7],o]=(b[st+nm:b.index(b'\0',st+nm)].decode('latin1'),struct.unpack_from('>H',b,q+14)[0],v,add)
    return X
def wrong(c,R,ad,S,sec):
    """list of (offset, name, expected address or value, found)"""
    H={};out=[]
    def test(o,n,s,t):
        if n and n[0]!='@' and not n.startswith('...') and s[5]==0 or n in S and n[0]!='@':
            if n.endswith('_%08X'%t): pass
            elif n not in S: out.append((o,n,'unknown name',hex(t)))
            elif S[n][0]!=t: out.append((o,n,hex(S[n][0]),hex(t)))
        elif 0<s[5]<len(sec) and sec[s[5]]:                       # constant kept in the object
            z=s[2] or 4;v=sec[s[5]][s[1]:s[1]+z];w=M.rd(t,z)
            if w is None or n[0]!='@' or v==w: return
            v,w=bytearray(v),bytearray(w)
            for i in range(0,len(v)-3,4):                         # pointers inside the constant: compare what they point to
                r=getattr(sec,'rel',{}).get((s[5],s[1]+i))
                if not r: continue
                g=M.U(bytes(w),i);k=r[2]+r[3]
                if r[0] in S and r[0][0]!='@': ok=S[r[0]][0]+r[3]==g
                elif 0<r[1]<len(sec) and sec[r[1]]: e=sec[r[1]][k:k+256].split(b'\0')[0]+b'\0';ok=M.rd(g,len(e))==e
                else: ok=False
                if ok: v[i:i+4]=w[i:i+4]
            if v!=w: out.append((o,n,bytes(v[:12]).hex(),bytes(w[:12]).hex()))
    for o,(t,n,add,s) in sorted(R.items()):
        w=M.U(M.rd(ad+(o&~3),4),0)
        if t==10: d=w&0x3fffffc;d-=0x4000000 if d&0x2000000 else 0;test(o,n,s,ad+(o&~3)+d-add)
        elif t==109 and (w>>16&31) in SDA: k=w&0xffff;k-=0x10000 if k&0x8000 else 0;test(o,n,s,SDA[w>>16&31]+k-add)
        elif t in(4,6):
            q=H.setdefault((n,add),{});q[t]=w&0xffff
            if 4 in q and 6 in q: test(o,n,s,((q[6]<<16)+(q[4]-0x10000 if q[4]&0x8000 else q[4])-add)&0xffffffff);q.pop(4)
    return out
def names():
    S=M.syms();return {k:v for k,v in S.items()}
if __name__=='__main__':
    S=names();N=collections.Counter();B=[]
    for f in json.load(open('config/RYOEA4/game.json')):
        p='build/RYOEA4/src/'+f.rsplit('.',1)[0]+'.o';F=M.elf(p);sec=sections(p)
        for n,(c,R) in F.items():
            if n not in S: continue
            ad,z=S[n]
            if M.cmpf(c,R,ad,z)[0]: N['differs']+=1;continue
            w=wrong(c,R,ad,S,sec);N['wrong reference' if w else 'fully right']+=1
            if w: B.append((f,'%08X'%ad,n,w[:3]))
    json.dump(B,open('build/work/strict.json','w'),indent=0);print(dict(N));[print(x) for x in B[:25]]
