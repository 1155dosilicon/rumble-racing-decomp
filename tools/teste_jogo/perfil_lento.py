"""Perfil das threads EE, GIF e GS so nos segundos lentos; chamado por medir.sh lento.
  python perfil_lento.py SEGUNDOS EXE LLVM_NM LOG [LIMITE]
Amostras fora do executavel (espera, copia de memoria) levam '<-' e a funcao do jogo ou do runtime que as chamou.
Cada linha [perf] do log fecha um segundo; as amostras dele so contam se ficou abaixo de LIMITE imagens novas/s (game_fps)."""
import ctypes as C,sys,time,re,subprocess,collections,bisect,struct
from ctypes import wintypes as W
sec,exe,nm,log=float(sys.argv[1]),*sys.argv[2:5]; LIMITE=float(sys.argv[5]) if len(sys.argv)>5 else 58.5
NOMES={'GameThread':'EE','GIFThread':'GIF','GSThread':'GS'}
k=C.WinDLL('kernel32',use_last_error=True)
k.OpenProcess.restype=k.OpenThread.restype=k.CreateToolhelp32Snapshot.restype=W.HANDLE
k.GetThreadDescription.argtypes=[W.HANDLE,C.POINTER(C.c_wchar_p)]; k.GetThreadContext.argtypes=[W.HANDLE,C.c_void_p]
class TE(C.Structure): _fields_=[('s',W.DWORD),('u',W.DWORD),('tid',W.DWORD),('pid',W.DWORD),('b',W.LONG),('d',W.LONG),('f',W.DWORD)]
pid=int(subprocess.run(['tasklist','/FI','IMAGENAME eq rumble_teste.exe','/FO','CSV','/NH'],capture_output=True,text=True,errors='replace').stdout.split('"')[3])
h=W.HANDLE(k.OpenProcess(0x1F0FFF,False,pid)); mods=(C.c_void_p*4)(); need=W.DWORD()
C.WinDLL('psapi').EnumProcessModules(h,mods,C.sizeof(mods),C.byref(need)); base=mods[0]
snap=W.HANDLE(k.CreateToolhelp32Snapshot(4,0)); e=TE(); e.s=C.sizeof(e); alvo={}; outras=[]
ok=k.Thread32First(snap,C.byref(e))
while ok:
    if e.pid==pid:
        x=W.HANDLE(k.OpenThread(0x85A,False,e.tid)); d=C.c_wchar_p(); k.GetThreadDescription(x,C.byref(d))
        if d.value in NOMES: alvo[NOMES[d.value]]=x
        else: outras.append(x)
    ok=k.Thread32Next(snap,C.byref(e))
def cpu(t):
    a=[C.c_ulonglong() for _ in range(4)]; k.GetThreadTimes(t,*[C.byref(x) for x in a]); return (a[2].value+a[3].value)/1e7
sy=[]
for l in subprocess.run([nm,'--defined-only','-n','-C',exe],capture_output=True,text=True,errors='replace').stdout.splitlines():
    p=l.split(' ',2)
    if len(p)==3 and p[1] in 'tTwW': sy.append((int(p[0],16),p[2]))
ad=[a for a,_ in sy]
f=open(exe,'rb').read(1024); pe=struct.unpack_from('<I',f,0x3c)[0]; ib=struct.unpack_from('<Q',f,pe+48)[0]; size=struct.unpack_from('<I',f,pe+80)[0]
def dentro(v): return 0x1000<=v-base<size
def nome(rip): return '<- '+rip if isinstance(rip,str) else ('<- ' if rip<0 else '')+sy[bisect.bisect_right(ad,abs(rip)-base+ib)-1][1] if rip else '<sistema ou espera>'
BIBLIOTECA=re.compile(r'^std::|^operator|^__|^mem|^pthread|^_') # interessa quem chamou a biblioteca padrao
db=C.WinDLL('dbghelp'); db.SymInitialize.argtypes=[W.HANDLE,C.c_char_p,W.BOOL]; db.SymInitialize(h,None,True)
class END(C.Structure): _fields_=[('o',C.c_uint64),('s',W.WORD),('m',C.c_int)]
class QUADRO(C.Structure): _fields_=[(n,END) for n in ('pc','ret','fp','sp','bs')]+[('ft',C.c_void_p),('par',C.c_uint64*4),('far',W.BOOL),('vir',W.BOOL),('res',C.c_uint64*3),('kd',C.c_uint64*32)]
db.StackWalk64.argtypes=[W.DWORD,W.HANDLE,W.HANDLE]+[C.c_void_p]*6
cadeias=collections.Counter() # de todos os segundos, nao so dos lentos
def chamador(x):
    "Com a thread parada, sobe a pilha ate a primeira funcao do executavel que nao seja da biblioteca padrao (0 = nenhuma)."
    f=QUADRO(); reg=lambda d:C.c_uint64.from_address(ctx+d).value
    for e,d in ((f.pc,0xF8),(f.fp,0xA0),(f.sp,0x98)): e.o=reg(d); e.m=3
    primeiro=0; cadeia=[]
    for _ in range(24):
        if not db.StackWalk64(0x8664,h,x,C.byref(f),ctx,None,db.SymFunctionTableAccess64,db.SymGetModuleBase64,None) or not f.pc.o: break
        if dentro(f.pc.o):
            primeiro=primeiro or f.pc.o
            if not BIBLIOTECA.match(nome(f.pc.o)): cadeia.append(re.sub(r'\(.*','',nome(f.pc.o))[-48:])
            if len(cadeia)==5: break
    if cadeia: cadeias[' < '.join(cadeia)]+=1
    return -primeiro if not cadeia else cadeia[0]
buf=C.create_string_buffer(1232+16); ctx=C.addressof(buf)+(-C.addressof(buf))%16
lento={n:collections.Counter() for n in alvo}; ns=segs=0; linhas=[]; fim=time.time()+sec
fh=open(log,'rb'); fh.seek(0,2); resto=b''
while time.time()<fim:
    c0={n:cpu(x) for n,x in alvo.items()}; o0=sum(map(cpu,outras)); t0=time.time(); w={n:[] for n in alvo}; n=0; m=None
    while not m and time.time()-t0<3:
        for q,x in alvo.items():
            if k.SuspendThread(x)==0xFFFFFFFF: continue
            C.c_uint32.from_address(ctx+0x30).value=0x10000B; k.GetThreadContext(x,ctx)
            rip=C.c_uint64.from_address(ctx+0xF8).value; w[q].append(rip if dentro(rip) else chamador(x)); k.ResumeThread(x)
        n+=1; time.sleep(0.002)
        if n%15==0: resto+=fh.read(); m=re.findall(rb'game_fps=([0-9.]+)[^\n]*\n',resto)
    if not m: continue
    resto=resto[resto.rfind(b'\n')+1:]; dt=time.time()-t0; v=min(map(float,m))
    if v<LIMITE:
        segs+=1; ns+=n; linhas.append(f'{v:5.1f} '+' '.join(f'{q} {100*(cpu(x)-c0[q])/dt:3.0f}%' for q,x in alvo.items())+f' demais {100*(sum(map(cpu,outras))-o0)/dt:4.0f}%')
        for q in w: lento[q].update(map(nome,w[q]))
print(f'\n{segs} segundos abaixo de {LIMITE}; vps e uso de cada thread:'); print('\n'.join(linhas[:60]))
for q in lento:
    print(f'\n== {q}')
    for s,c in lento[q].most_common(22): print(f'{100*c/max(ns,1):5.1f}  {s[:130]}')
print('\n== esperas e chamadas fora do executavel, com quem as pediu (corrida inteira)')
for s,c in cadeias.most_common(16): print(f'{c:6}  {s}')
