# Amostra as 3 threads mais ocupadas do jogo aberto e lista as funcoes mais quentes.
# Uso: python perfil.py PID SEGUNDOS EXE LLVM_NM
import ctypes as C,sys,time,subprocess,bisect,collections
from ctypes import wintypes as W
k=C.WinDLL('kernel32',use_last_error=True); ps=C.WinDLL('psapi')
pid,sec,exe,nm=int(sys.argv[1]),float(sys.argv[2]),sys.argv[3],sys.argv[4]
k.OpenProcess.restype=k.OpenThread.restype=k.CreateToolhelp32Snapshot.restype=W.HANDLE
class TE(C.Structure): _fields_=[('s',W.DWORD),('u',W.DWORD),('tid',W.DWORD),('pid',W.DWORD),('b',W.LONG),('d',W.LONG),('f',W.DWORD)]
h=W.HANDLE(k.OpenProcess(0x1F0FFF,False,pid)); mods=(C.c_void_p*4)(); need=W.DWORD()
ps.EnumProcessModules(h,mods,C.sizeof(mods),C.byref(need)); base=mods[0]
snap=W.HANDLE(k.CreateToolhelp32Snapshot(4,0)); e=TE(); e.s=C.sizeof(e); T=[]
ok=k.Thread32First(snap,C.byref(e))
while ok:
    if e.pid==pid: T.append((e.tid,W.HANDLE(k.OpenThread(0x5A,False,e.tid))))
    ok=k.Thread32Next(snap,C.byref(e))
def cpu(t):
    a=[C.c_ulonglong() for _ in range(4)]; k.GetThreadTimes(t,*[C.byref(x) for x in a]); return (a[2].value+a[3].value)/1e7
c0={t:cpu(x) for t,x in T}; t0=time.time(); time.sleep(2)
use=sorted(((cpu(x)-c0[t],t,x) for t,x in T),key=lambda z:-z[0]); dt=time.time()-t0
print('cpu por thread %:',[(t,round(100*u/dt)) for u,t,x in use[:10]])
sy=[]
import re
out=subprocess.run([nm,'--defined-only','-n','-C',exe],capture_output=True,text=True,errors='replace').stdout
for l in out.splitlines():
    p=l.split(' ',2)
    if len(p)==3 and p[1] in 'tTwW': sy.append((int(p[0],16),p[2]))
import struct
f=open(exe,'rb').read(1024); pe=struct.unpack_from('<I',f,0x3c)[0]; ib=struct.unpack_from('<Q',f,pe+24+24)[0]; size=struct.unpack_from('<I',f,pe+24+56)[0]
ad=[a for a,_ in sy]
buf=C.create_string_buffer(1232+16); off=(-C.addressof(buf))%16; ctx=C.addressof(buf)+off
k.GetThreadContext.argtypes=[W.HANDLE,C.c_void_p]
hot=use[:3]; H={t:collections.Counter() for _,t,_ in hot}; n=0; end=time.time()+sec
while time.time()<end:
    for _,t,x in hot:
        k.SuspendThread(x); C.c_uint32.from_address(ctx+0x30).value=0x100001; r=k.GetThreadContext(x,ctx); k.ResumeThread(x)
        rip=C.c_uint64.from_address(ctx+0xF8).value; o=rip-base
        H[t][sy[bisect.bisect_right(ad,o+ib)-1][1] if 0<=o<size else '<sistema>']+=1
    n+=1; time.sleep(0.001)
for u,t,x in hot:
    print(f'\n== thread {t} cpu {100*u/dt:.0f}% amostras {n}')
    g=collections.Counter()
    for s,c in H[t].items():
        g['EE recompilado' if re.match(r'(sub|FUN|func|entry)_',s) else 'VU1 recompilado' if re.search(r'vu1.*(block|prog)|^vu_',s,re.I) else 'outros']+=c
    print({a:round(100*b/n,1) for a,b in g.items()})
    for s,c in H[t].most_common(32): print(f'{100*c/n:5.1f}  {s[:120]}')
