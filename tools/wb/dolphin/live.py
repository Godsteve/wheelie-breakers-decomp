"""Run the game in Dolphin, drive it with a virtual Classic Controller and log which functions run.
Nothing of the user's own Dolphin settings is touched: every run has its own settings folder.
usage: see Live; tools/wb/dolphin/session.py keeps a game open and takes commands"""
import socket,struct,zlib,threading,time,os,re,subprocess,json,glob
EXE=os.environ.get('WB_DOLPHIN',r'F:\Dolphin-x64 emulator\Dolphin.exe')
ISO=os.environ.get('WB_ISO',os.path.expanduser(r"~\Downloads\Yu-Gi-Oh! 5D's - Wheelie Breakers (USA).nkit.iso"))
class Pad(threading.Thread):
    """DSU (cemuhook) server with one pad"""
    B1={'share':0,'l3':1,'r3':2,'options':3,'up':4,'right':5,'down':6,'left':7}
    B2={'l2':0,'r2':1,'l':2,'r':3,'x':4,'a':5,'b':6,'y':7}          # x=Triangle a=Circle b=Cross y=Square
    AN=['left','down','right','up','y','b','a','x','r','l','r2','l2']
    def __init__(s,port):
        super().__init__(daemon=True);s.k=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);s.k.bind(('127.0.0.1',port));s.k.settimeout(.004)
        s.held=set();s.stick=[0.0,0.0];s.cl=None;s.n=0;s.seen=0;s.start()
    def pk(s,t,b):
        d=struct.pack('<I',t)+b;h=b'DSUS'+struct.pack('<HHII',1001,len(d),0,77);c=zlib.crc32(h+d);return b'DSUS'+struct.pack('<HHII',1001,len(d),c,77)+d
    HEAD=lambda s,i:struct.pack('<BBBB6sB',i,2 if i==0 else 0,2,2,b'\x02\x00\x00\x00\x00\x01',5)
    def data(s):
        h=s.held;s.n+=1;b1=sum(1<<v for k,v in s.B1.items() if k in h);b2=sum(1<<v for k,v in s.B2.items() if k in h);q=lambda v:max(0,min(255,int(128+v*127)))
        b=s.HEAD(0)+b'\x01'+struct.pack('<I',s.n)+bytes([b1,b2,int('ps' in h),int('touch' in h),q(s.stick[0]),q(s.stick[1]),128,128])
        b+=bytes(255 if k in h else 0 for k in s.AN)+bytes(12)+struct.pack('<Q',int(time.time()*1e6))+struct.pack('<6f',0,-1,0,0,0,0);return s.pk(0x100002,b)
    def run(s):
        last=0
        while 1:
            try:
                m,a=s.k.recvfrom(2048);t=struct.unpack('<I',m[16:20])[0]
                if t==0x100001:
                    n=struct.unpack('<i',m[20:24])[0]
                    for i in m[24:24+n]: s.k.sendto(s.pk(t,s.HEAD(i)+b'\0'),a)
                elif t==0x100002: s.cl=a;s.seen=time.time()
            except(socket.timeout,ConnectionResetError): pass
            if s.cl and time.time()-last>.004:
                last=time.time()
                try: s.k.sendto(s.data(),s.cl)
                except OSError: pass
    def press(s,*b,t=.12,gap=.25): s.held|=set(b);time.sleep(t);s.held-=set(b);time.sleep(gap)
class Gdb:
    """client for Dolphin's debug connection"""
    def __init__(s,port,tries=60):
        for i in range(tries):
            try: s.k=socket.create_connection(('127.0.0.1',port),2);break
            except OSError: time.sleep(.5)
        s.k.setsockopt(socket.IPPROTO_TCP,socket.TCP_NODELAY,1);s.k.settimeout(10);s.b=b'';s.running=False
    def send(s,q): q=q.encode();s.k.sendall(b'$'+q+b'#%02x'%(sum(q)&255))
    def recv(s,timeout=10):
        end=time.time()+timeout
        while 1:
            m=re.search(rb'\$([^#]*)#..',s.b)
            if m: s.b=s.b[m.end():];s.k.sendall(b'+');return m[1].decode()
            s.k.settimeout(max(.001,end-time.time()))
            try: d=s.k.recv(65536)
            except socket.timeout: return None
            if not d: raise ConnectionError('Dolphin closed')
            s.b+=d
            if time.time()>end: return None
    def cmd(s,q): s.send(q);return s.recv()
    def bp(s,a): return s.cmd(f'Z0,{a:x},4')
    def unbp(s,a): return s.cmd(f'z0,{a:x},4')
    def cont(s): s.send('c');s.running=True
    def brk(s):
        s.k.sendall(b'\x03');r=s.recv();s.running=False;return r
    def regs(s): h=s.cmd('g');return [int(h[i*8:i*8+8],16) for i in range(32)]
    def reg(s,n): return int(s.cmd(f'p{n:x}'),16)
    def read(s,a,n):
        o=b''
        while n>0: k=min(n,1024);r=s.cmd(f'm{a:x},{k:x}');assert r and not r.startswith('E'),r;o+=bytes.fromhex(r);a+=k;n-=k
        return o
    def write(s,a,d): return s.cmd(f'M{a:x},{len(d):x}:{d.hex()}')
class Mem:
    """read and write the memory of the emulated Wii inside our own Dolphin process"""
    def __init__(s,pid,wait=40):
        import ctypes as C,ctypes.wintypes as T;s.C=C;s.K=C.WinDLL('kernel32',use_last_error=True);s.K.OpenProcess.restype=C.c_void_p
        class MBI(C.Structure): _fields_=[('base',C.c_uint64),('abase',C.c_uint64),('ap',C.c_uint32),('p1',C.c_uint32),('size',C.c_uint64),('state',C.c_uint32),('prot',C.c_uint32),('type',C.c_uint32),('p2',C.c_uint32)]
        s.h=C.c_void_p(s.K.OpenProcess(0x438,False,pid));s.m1=s.m2=None;end=time.time()+wait
        while time.time()<end:
            a=0;m=MBI();L=[]
            while s.K.VirtualQueryEx(s.h,C.c_void_p(a),C.byref(m),C.sizeof(m)):
                if m.type==0x40000 and m.state==0x1000: L.append((m.base,m.size))
                a=m.base+m.size
            for b,z in L:
                if z==0x2000000 and s.raw(b,4)==b'RYOE': s.m1=b;break
            if s.m1:
                s.m2=next((b for b,z in L if z==0x4000000 and b>s.m1),None);return
            time.sleep(.3)
        raise RuntimeError('game memory not found')
    def raw(s,a,n):
        b=s.C.create_string_buffer(n);k=s.C.c_size_t();s.K.ReadProcessMemory(s.h,s.C.c_void_p(a),b,s.C.c_size_t(n),s.C.byref(k));return b.raw[:k.value]
    def host(s,a): return s.m2+a-0x90000000 if a>=0x90000000 else s.m1+a-0x80000000
    def read(s,a,n): return s.raw(s.host(a),n)
    def u32(s,a): return struct.unpack('>I',s.read(a,4))[0]
    def write(s,a,d): k=s.C.c_size_t();return s.K.WriteProcessMemory(s.h,s.C.c_void_p(s.host(a)),bytes(d),s.C.c_size_t(len(d)),s.C.byref(k))
class Live:
    def __init__(s,user,gport,dport,state=None,dol=None,speed=1.0,frames=True,debug=True,gdb=True,core=''):
        s.user=user;c=user+'/Config';os.makedirs(c,exist_ok=True);W=lambda f,t:open(c+'/'+f,'w').write(t)
        W('Dolphin.ini',f"""[Analytics]
PermissionAsked = True
Enabled = False
[Interface]
SkipNKitWarning = True
ConfirmStop = False
UsePanicHandlers = False
DebugModeEnabled = {debug}
HotkeysRequireFocus = False
OnScreenDisplayMessages = False
PauseOnFocusLost = False
[General]
HotkeysRequireFocus = False
{f'GDBPort = {gport}' if gdb else ''}
[Input]
BackgroundInput = True
[DSP]
Backend = No Audio Output
[Movie]
DumpFrames = {frames}
DumpFramesSilent = True
[Core]
WiiSDCard = False
{core}
EmulationSpeed = {speed}
EnableCheats = False
[AutoUpdate]
UpdateTrack =
""")
        W('GFX.ini','[Settings]\nDumpFramesAsImages = True\nPNGCompressionLevel = 1\nInternalResolution = 1\n')
        W('DSUClient.ini',f'[Server]\nEnabled = True\nEntries = pad:127.0.0.1:{dport};\n')
        W('WiimoteNew.ini',"""[Wiimote1]
Source = 1
Device = DSUClient/0/pad
Extension = Classic
Classic/Buttons/A = `Circle`
Classic/Buttons/B = `Cross`
Classic/Buttons/X = `Triangle`
Classic/Buttons/Y = `Square`
Classic/Buttons/ZL = `L2`
Classic/Buttons/ZR = `R2`
Classic/Buttons/- = `L3`
Classic/Buttons/+ = `R3`
Classic/Buttons/Home = `PS`
Classic/Triggers/L = `L1`
Classic/Triggers/R = `R1`
Classic/Triggers/L-Analog = `L1`
Classic/Triggers/R-Analog = `R1`
Classic/D-Pad/Up = `Pad N`
Classic/D-Pad/Down = `Pad S`
Classic/D-Pad/Left = `Pad W`
Classic/D-Pad/Right = `Pad E`
Classic/Left Stick/Up = `Left Y+`
Classic/Left Stick/Down = `Left Y-`
Classic/Left Stick/Left = `Left X-`
Classic/Left Stick/Right = `Left X+`
[Wiimote2]
Source = 0
[Wiimote3]
Source = 0
[Wiimote4]
Source = 0
""")
        W('Hotkeys.ini','[Hotkeys]\nDevice = DSUClient/0/pad\nSave State/Save State Slot 1 = `Share`\n')
        s.pad=Pad(dport);a=[EXE,'-b','-u',user]+(['-s',state] if state else [])+['-e',dol or ISO];s.p=subprocess.Popen(a);s.g=Gdb(gport) if gdb else None;s.t0=time.time();s.hits=[];s.left=set();s.F=user+'/Dump/Frames';s.shots=user+'/shots';os.makedirs(s.shots,exist_ok=True)
        s.feed=int(9000*(speed or 1.6));s.fed=time.time();s.stop=False;threading.Thread(target=s.prune,daemon=True).start()
    def prune(s):
        """keep one picture every half second"""
        last=0
        while not s.stop:
            L=sorted(glob.glob(s.F+'/*.png'),key=lambda f:int(re.findall(r'\d+',f)[-1]))[:-3]
            for f in L:
                try:
                    m=os.path.getmtime(f)
                    if m-last>=.5: last=m;os.replace(f,s.shots+f'/{m-s.t0:08.1f}.png')
                    else: os.remove(f)
                except OSError: pass
            time.sleep(.3)
    def arm(s,A):
        for a in A: s.g.bp(a);s.left.add(a)
    def pump(s,sec,label=''):
        """let the game run for SEC seconds; log and remove every breakpoint that is hit"""
        end=time.time()+sec
        if not s.g.running: s.g.cont()
        while time.time()<end:
            # Dolphin looks for a message about 7,300 times per game second and waits about 1 ms when there is none.
            # A supply of acknowledgements ('+', ignored) keeps the game at full speed.
            now=time.time();n=int(min(.1,now-s.fed)*s.feed);s.fed=now
            if n: s.g.k.setblocking(True);s.g.k.sendall(b'+'*n)
            r=s.g.recv(max(.001,min(.01,end-time.time())))
            if r is None: continue
            s.g.running=False;pc=s.g.reg(64);R=s.g.regs();lr=s.g.reg(67)
            if pc in s.left: s.g.unbp(pc);s.left.discard(pc);s.hits.append([round(time.time()-s.t0,2),'%08X'%pc,'%08X'%lr,['%08X'%x for x in R[3:11]],label])
            else: s.hits.append([round(time.time()-s.t0,2),'%08X'%pc,'stop',r,label])
            s.g.cont()
    def close(s):
        s.stop=True
        try: s.g and s.g.k.close()
        except OSError: pass
        s.p.terminate();s.p.wait()
