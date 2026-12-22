# Perfil so dos segundos abaixo de 58,5 vsyncs/s; chamado por medir.sh lento. Reaproveita trechos do perfil.py.
import ctypes as C,sys,time,re,subprocess,collections,bisect,struct
from ctypes import wintypes as W
src=open(sys.argv[5]).read(); a=src.index("c0={t:cpu"); exec(src[src.index("import ctypes"):a])
log=sys.argv[6]; sec=float(sys.argv[2])
x0={t:cpu(x) for t,x in T}; time.sleep(1.5); use=sorted(((cpu(x)-x0[t],t,x) for t,x in T),key=lambda z:-z[0])[:9]
b=src[src.index("sy=[]"):src.index("hot=use[:3]")]; exec(b)
def name(rip):
    o=rip-base
    return sy[bisect.bisect_right(ad,o+ib)-1][1] if 0<=o<size else '<sistema>'
two=use[:2]; slow={t:collections.Counter() for _,t,_ in two}; ns=0; end=time.time()+sec; pos=len(open(log,'rb').read())
while time.time()<end:
    c0={t:cpu(x) for _,t,x in use}; t0=time.time(); W_={t:collections.Counter() for _,t,_ in two}; n=0
    while True:
        for _,t,x in two:
            k.SuspendThread(x); C.c_uint32.from_address(ctx+0x30).value=0x100001; k.GetThreadContext(x,ctx); k.ResumeThread(x)
            W_[t][name(C.c_uint64.from_address(ctx+0xF8).value)]+=1
        n+=1; time.sleep(0.001)
        d=open(log,'rb').read()[pos:] if n%20==0 else b''
        m=re.findall(rb'guest_vps=([0-9.]+)',d)
        if m: pos+=len(d); break
        if time.time()-t0>3: m=[b'0']; break
    dt=time.time()-t0; v=float(m[-1])
    if v<58.5:
        print(f'vps {v:5.1f} cpu',[round(100*(cpu(x)-c0[t])/dt) for _,t,x in use]); ns+=n
        for t in slow: slow[t].update(W_[t])
for t in slow:
    print('\n== lento, thread',t)
    for s,c in slow[t].most_common(16): print(f'{100*c/max(ns,1):5.1f} {s[:95]}')
