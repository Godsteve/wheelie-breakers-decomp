"""Keep one self-counting game open and take commands over localhost.
start:   python tools/wb/dolphin/session.py serve USERDIR DOL PORT [STATE]      (run in the background)
command: python tools/wb/dolphin/session.py PORT 'python expression or statements'
inside a command:
  press('a')  press('down',n=3)  hold('b',2.0)  stick(1,0,2.0)  wait(2)        buttons: a b x y l r l2 r2 up down left right l3(-) r3(+) ps(home)
  mark('NAME')   store what ran since the last mark as DIR/marks/NN_NAME.json with a picture
  shot()         path of a picture of the screen now        u32(a) s16(a) f32(a) read(a,n) write(a,bytes)
  save()         write save state 1                         fn('Name') -> calls, callers and arguments so far
  off('Name')    switch a function off (returns 0 at once); off('Name',1) returns 1; on('Name') or on() = normal again
  since(2,'Race') what runs during 2 seconds, names filtered by a pattern
  keep('b')      keep buttons held until free()"""
import sys,os,time,json,struct,shutil,glob,re,threading
from http.server import BaseHTTPRequestHandler,HTTPServer
from urllib.request import urlopen,Request
def serve(user,dol,port,state=None):
    sys.path[:0]=['tools/wb','tools/wb/dolphin'];import live as L,match as M
    J=json.load(open(dol+'.json'));A=J['funcs'];REC=J['rec'];Y=M.syms();N={a:n for n,(a,z) in Y.items()};SO=sorted((a,z,n) for n,(a,z) in Y.items() if z);import bisect;SA=[x[0] for x in SO]
    def where(a):
        i=bisect.bisect(SA,a)-1;return SO[i][2] if i>=0 and a<SO[i][0]+SO[i][1] else '%08X'%a
    v=L.Live(user,port+1000,port+2000,dol=dol,debug=False,gdb=False,state=state);m=L.Mem(v.p.pid);os.makedirs(user+'/marks',exist_ok=True);st={'n':len(glob.glob(user+'/marks/*.json')),'last':None}
    def table(): b=m.read(REC,64*len(A));return [struct.unpack('>16I',b[64*i:64*i+64]) for i in range(len(A))]
    def shot(name=None):
        L_=sorted((f for f in glob.glob(v.F+'/*.png') if os.path.getmtime(f)>=v.t0),key=lambda f:int(re.findall(r'\d+',f)[-1]))[:-1]+[None]
        for f in L_[-2::-1]:
            t=name or user+'/now.png'
            try: shutil.copy(f,t);return t
            except OSError: pass
        f=sorted(glob.glob(v.shots+'/*.png'))
        if f: t=name or user+'/now.png';shutil.copy(f[-1],t);return t
    def mark(name):
        T=table();P=st['last'];R={}
        for i,r in enumerate(T):
            d=r[0]-(P[i][0] if P else 0)
            if d>0: R['%08X'%A[i]]={'name':N[A[i]],'calls':d,'new':not P or P[i][0]==0,'from':where(r[8]-4),'args':['%X'%x for x in r[9:15]]}
        st['last']=T;b=user+'/marks/%02d_%s'%(st['n'],name);st['n']+=1;json.dump(R,open(b+'.json','w'),indent=0);shot(b+'.png');return f"{b}: {len(R)} functions ran, {sum(x['new'] for x in R.values())} for the first time"
    def press(*b,n=1,t=.12,gap=.3):
        for _ in range(n): v.pad.press(*b,t=t,gap=gap)
    def hold(b,t): v.pad.press(*b.split('+'),t=t,gap=.1)
    def stick(x,y,t): v.pad.stick=[x,y];time.sleep(t);v.pad.stick=[0,0]
    def fn(n): a=Y[n][0];r=struct.unpack('>16I',m.read(REC+64*A.index(a),64));return dict(calls=r[0],first_from=where(r[1]-4),first=['%X'%x for x in r[2:8]],last_from=where(r[8]-4),last=['%X'%x for x in r[9:15]])
    def off(n,ret=0): a=int(n,16) if n not in Y else Y[n][0];m.write(REC+64*A.index(a)+60,struct.pack('>I',ret+1));return f'{N[a]} now returns {ret} at once'
    def on(*n):
        for x in n or [N[a] for a in A]: m.write(REC+64*A.index(Y[x][0])+60,bytes(4))
    def since(sec,pat='.'):
        P=table();time.sleep(sec);T=table();return '\n'.join(f"{T[i][0]-P[i][0]:6d} {A[i]:08X} {N[A[i]]} from {where(T[i][8]-4)} args {' '.join('%X'%x for x in T[i][9:15])}" for i in range(len(A)) if T[i][0]!=P[i][0] and re.search(pat,N[A[i]]))
    G=dict(v=v,off=off,on=on,since=since,m=m,press=press,hold=hold,stick=stick,wait=time.sleep,mark=mark,shot=shot,read=m.read,write=m.write,u32=m.u32,s16=lambda a:struct.unpack('>h',m.read(a,2))[0],f32=lambda a:struct.unpack('>f',m.read(a,4))[0],
        fn=fn,table=table,A=A,N=N,Y=Y,where=where,struct=struct,time=time,save=lambda:v.pad.press('share',t=.15,gap=1.5),keep=lambda b:v.pad.held.update(b.split('+')),free=v.pad.held.clear)
    class H(BaseHTTPRequestHandler):
        def do_POST(s):
            q=s.rfile.read(int(s.headers['Content-Length'])).decode();o=[];G['print']=lambda *a:o.append(' '.join(map(str,a)))
            try:
                if q=='quit': o.append('closing');threading.Thread(target=srv.shutdown).start()
                else:
                    import ast;T=ast.parse(q)
                    if T.body and isinstance(T.body[-1],ast.Expr): e=ast.Expression(T.body.pop().value);exec(compile(T,'c','exec'),G);r=eval(compile(e,'c','eval'),G);r is None or o.append(str(r))
                    else: exec(compile(T,'c','exec'),G)
            except Exception as e: o.append('ERROR '+repr(e))
            if v.p.poll() is not None: o.append('DOLPHIN HAS CLOSED')
            b='\n'.join(o).encode();s.send_response(200);s.send_header('Content-Length',str(len(b)));s.end_headers();s.wfile.write(b)
        def log_message(s,*a): pass
    srv=HTTPServer(('127.0.0.1',port),H);print('ready',flush=True)
    try: srv.serve_forever()
    finally: v.close()
if __name__=='__main__':
    if sys.argv[1]=='serve': serve(sys.argv[2],sys.argv[3],int(sys.argv[4]),*sys.argv[5:6])
    else: print(urlopen(Request('http://127.0.0.1:'+sys.argv[1],data=(sys.argv[2] if sys.argv[2]!='-' else sys.stdin.read()).encode()),timeout=170).read().decode())
