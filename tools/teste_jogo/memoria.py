"""Memoria do jogo aberto, para procurar vazamentos.
  python memoria.py                 uma linha: privada (o que vaza aparece aqui), residente e pico, em MB
  python memoria.py --regioes       tambem agrupa a memoria reservada pelo processo, por tamanho de alocacao
  python memoria.py --cada S [N]    uma linha a cada S segundos, N vezes (padrao: ate o jogo fechar)
A residente ("Memoria" do tasklist) tambem sobe quando o jogo toca pela primeira vez paginas ja reservadas."""
import ctypes as C,sys,time,subprocess,collections
from ctypes import wintypes as W
k=C.WinDLL('kernel32',use_last_error=True); k.OpenProcess.restype=W.HANDLE
class PMC(C.Structure): _fields_=[('cb',W.DWORD),('pf',W.DWORD)]+[(n,C.c_size_t) for n in ('pico','res','a','b','c','d','pag','picopag','priv')]
class MBI(C.Structure): _fields_=[('b',C.c_void_p),('ab',C.c_void_p),('ap',W.DWORD),('pi',W.WORD),('s',C.c_size_t),('st',W.DWORD),('p',W.DWORD),('t',W.DWORD)]
k.VirtualQueryEx.argtypes=[W.HANDLE,C.c_void_p,C.c_void_p,C.c_size_t]
k.K32GetProcessMemoryInfo.argtypes=[W.HANDLE,C.c_void_p,W.DWORD]
k.WaitForSingleObject.argtypes=[W.HANDLE,W.DWORD]
o=subprocess.run(['tasklist','/FI','IMAGENAME eq rumble_teste.exe','/FO','CSV','/NH'],capture_output=True,text=True,errors='replace').stdout.split('"')
if len(o)<4: sys.exit('o jogo de teste nao esta aberto')
h=W.HANDLE(k.OpenProcess(0x100410,False,int(o[3]))); MB=1/1048576
def linha(rotulo=''):
    if k.WaitForSingleObject(h,0)==0: return False # ja fechou; o identificador aberto ainda responderia
    p=PMC(); p.cb=C.sizeof(p)
    if not k.K32GetProcessMemoryInfo(h,C.byref(p),p.cb) or not p.res: return False
    print(f'{rotulo}privada {p.priv*MB:.1f} residente {p.res*MB:.1f} pico {p.pico*MB:.1f} MB',flush=True); return True
def regioes():
    # soma por alocacao: tipo (privada, mapeada, imagem) e tamanho confirmado
    tam=collections.Counter(); a=0; m=MBI(); tipo={}
    while k.VirtualQueryEx(h,a,C.byref(m),C.sizeof(m)):
        if m.st==0x1000: tam[m.ab]+=m.s; tipo[m.ab]={0x20000:'privada',0x40000:'mapeada',0x1000000:'imagem'}.get(m.t,'?')
        a=(m.b or 0)+m.s
    g=collections.defaultdict(lambda:[0,0])
    for ab,s in tam.items():
        c=g[(tipo[ab],f'{s*MB:.1f} MB' if s>=1048576 else '< 1 MB')]; c[0]+=1; c[1]+=s
    for (t,s),(n,b) in sorted(g.items(),key=lambda x:-x[1][1])[:30]: print(f'  {t:8} {n:4} x {s:>9} = {b*MB:7.1f} MB')
if '--cada' in sys.argv:
    q=sys.argv[sys.argv.index('--cada')+1:]; n=int(q[1]) if len(q)>1 else 1<<30; t0=time.time()
    while n and linha(f'{time.time()-t0:5.0f} s: '): n-=1; time.sleep(float(q[0]))
else:
    linha()
    if '--regioes' in sys.argv: regioes()
