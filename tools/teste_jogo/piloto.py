"""Piloto de teste: dirige o carro do jogador pela linha de corrida que a IA do jogo usa.
Os comandos vao pelo pad.txt, como os de um jogador. So mexe na memoria do rumble_teste.exe com --poderes ou --nitro.
  python piloto.py SEGUNDOS [--sem-poder | --poderes [A,B,...]] [--ritmo S] [--manobras] [--nitro]
--nitro premia o jogador como se tivesse acertado uma manobra (pontos variados, um premio a cada S segundos).
--manobras segura R2 e gira o carro enquanto ele esta no ar, o que rende nitro ao pousar.
--poderes da ao jogador os power-ups listados (padrao: os tipos 0 a 11), um a cada 3 s, e aperta o botao de usar.
--gravar V grava os comandos do GS (gs_N.gsr) quando os vsyncs/s ficam abaixo de V, e de novo a cada piora de 15%.
--blocos S da um tipo so durante S segundos antes de passar ao seguinte, mostra os vsyncs/s de cada tipo e
fotografa a primeira queda abaixo de 50 de cada um (poder_N.png). Usar com --ritmo 1.
Sai com 0 no fim do tempo, 3 se o jogo parar de desenhar (ver travamento.txt) e 4 se ele fechar."""
import ctypes as C,subprocess,struct
from ctypes import wintypes as W
k=C.WinDLL('kernel32',use_last_error=True); k.OpenProcess.restype=W.HANDLE
class MBI(C.Structure): _fields_=[('b',C.c_void_p),('ab',C.c_void_p),('ap',W.DWORD),('pi',W.WORD),('s',C.c_size_t),('st',W.DWORD),('p',W.DWORD),('t',W.DWORD)]
k.ReadProcessMemory.argtypes=[W.HANDLE,C.c_void_p,C.c_void_p,C.c_size_t,C.c_void_p]; k.VirtualQueryEx.argtypes=[W.HANDLE,C.c_void_p,C.c_void_p,C.c_size_t]

class Ram:
    "Memoria do PS2 dentro do rumble_teste.exe, so leitura."
    def __init__(s,exe='rumble_teste.exe',elf='disc/SLUS_201.74'):
        o=subprocess.run(['tasklist','/FI',f'IMAGENAME eq {exe}','/FO','CSV','/NH'],capture_output=True,text=True,errors='replace').stdout
        s.pid=int(o.split('"')[3]); s.h=k.OpenProcess(0x438,False,s.pid)
        d=open(elf,'rb').read(); ph=struct.unpack_from('<I',d,28)[0]; _,off,va=struct.unpack_from('<III',d,ph+32); sig=d[off:off+64]
        a=0; m=MBI(); s.base=None
        while k.VirtualQueryEx(s.h,a,C.byref(m),C.sizeof(m)):
            if m.st==0x1000 and m.s>=0x2000000:
                for x in range(0,0x2000,16):
                    if s._r((m.b or 0)+x+va,64)==sig: s.base=(m.b or 0)+x; break
            if s.base: break
            a=(m.b or 0)+m.s
        if not s.base: raise SystemExit('RAM do jogo nao encontrada')
    def _r(s,a,n):
        b=C.create_string_buffer(n); g=C.c_size_t(); k.ReadProcessMemory(s.h,a,b,n,C.byref(g)); return b.raw[:g.value]
    def write(s,a,b): k.WriteProcessMemory(W.HANDLE(s.h),C.c_void_p(s.base+a),b,C.c_size_t(len(b)),None)
    def read(s,a,n): return s._r(s.base+a,n)

import sys,time,math,os,re
GP=0x1F16F0; JOGADOR=GP+0xBB0; NOS=GP+0x1050
def main():
    dur=float(sys.argv[1]); poder='--sem-poder' not in sys.argv
    pasta=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','build','rumble-teste'); pad=os.path.join(pasta,'pad.txt'); log=os.path.join(pasta,'erro.log')
    raiz=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'); r=Ram(elf=os.path.join(raiz,'disc','SLUS_201.74')) if os.path.exists(os.path.join(raiz,'disc')) else Ram()
    u=lambda a:struct.unpack('<I',r.read(a,4))[0]
    car=u(JOGADOR); base=u(NOS)
    if not (0x100000<car<0x2000000 and 0x100000<base<0x2000000): sys.exit('nao ha corrida em andamento')
    # nos alcancaveis a partir dos seguidos pela IA: posicao em +4, ate 2 sucessores em +0x14
    nos={}; e=u(GP+0x1178); pend=[]
    while 0x100000<e<0x2000000 and len(pend)<8: pend.append(struct.unpack('<h',r.read(u(e+0x158)+0x4E,2))[0]); e=u(e+0x15C)
    while pend:
        n=pend.pop()
        if n<0 or n in nos: continue
        b=r.read(base+32*n,32); nos[n]=(struct.unpack_from('<3f',b,4),[x for x in struct.unpack_from('<2h',b,0x14) if x>=0]); pend+=nos[n][1]
    print('carro',hex(car),'nos da pista',len(nos),flush=True)
    def pose():
        b=r.read(car+0x30,0x20); return struct.unpack_from('<3f',b,16),struct.unpack_from('<3f',b,0)
    def escreve(m,x,y=128):
        try:
            with open(pad,'w') as f: f.write(f'{m:04x} {x} {y} 128 128\n')
        except OSError: pass
    manobras='--manobras' in sys.argv; saltos=noar=0; maxalto=0.
    nitro='--nitro' in sys.argv; fis=0; nnitro=0; ultn=time.time()
    if nitro:
        fis=next((x for o in range(0,0x190,4) if 0x100000<(x:=u(car+o))<0x1FFF000 and u(x+0xA08)==car),0)
        if not fis: sys.exit('dados fisicos do carro nao encontrados')
    dar=[]; ndar=0; ultdar=0.; usos={}; antes=None
    if '--poderes' in sys.argv:
        q=sys.argv[sys.argv.index('--poderes')+1:]; dar=[int(x) for x in q[0].split(',')] if q and q[0][0].isdigit() else list(range(12))
    bloco=float(sys.argv[sys.argv.index('--blocos')+1]) if '--blocos' in sys.argv else 0; porbloco={}; fotos=set()
    gravar=float(sys.argv[sys.argv.index('--gravar')+1]) if '--gravar' in sys.argv else 0; gravou=0.; ngrav=0
    t0=time.time(); hist=[]; preso=t0; ult=pose()[0]; tult=t0; atual=None; seg=[]; ini=os.path.getsize(log); buf=b''; tlog=t0; dist=0.; resg=0; ate=0; mask=0x4000
    while time.time()-t0<dur:
        t=time.time(); p,f=pose()
        if not math.isfinite(sum(p)): break
        cand=nos if atual is None else {atual,*nos[atual][1],*(k for j in nos[atual][1] for k in nos[j][1])}
        atual=min(cand,key=lambda n:math.dist(nos[n][0],p))
        if math.dist(nos[atual][0],p)>25: atual=min(nos,key=lambda n:math.dist(nos[n][0],p))
        # ponto-alvo a uma distancia que cresce com a velocidade
        v=math.dist(p,ult)/max(t-tult,1e-3) if t>tult else 0.; dist+=math.dist(p,ult); ult=p; tult=t; hist.append(v); hist=hist[-20:]; vm=sum(hist)/len(hist)
        alvo=atual; falta=6+vm*0.45
        for _ in range(40):
            if not nos[alvo][1]: break
            q=nos[alvo][1][0]; falta-=math.dist(nos[alvo][0],nos[q][0]); alvo=q
            if falta<=0: break
        a=nos[alvo][0]; dx,dz=a[0]-p[0],a[2]-p[2]
        ang=math.atan2(f[2]*dx-f[0]*dz,f[0]*dx+f[2]*dz)*SINAL
        x=int(max(0,min(255,128+127*max(-1,min(1,ang*2.2)))))
        b=0x4000 if abs(ang)<1.1 or vm<4 else 0
        if vm>0.8: preso=t
        if t-preso>3.5: ate=t+1.6; mask=0x0001; preso=t+2; resg+=1
        alto=struct.unpack('<f',r.read(car+0x70,4))[0]; maxalto=max(maxalto,alto if alto<1e4 else 0)
        slot=struct.unpack('<2b',r.read(car+0x134,2))
        if antes is not None and antes>=0 and slot[0]!=antes: usos[antes]=usos.get(antes,0)+1
        antes=slot[0]
        if dar and slot[0]<0 and t-ultdar>RITMO:
            tipo=dar[int((t-t0)/bloco)%len(dar)] if bloco else dar[ndar%len(dar)]; ndar+=1; ultdar=t; antes=tipo
            r.write(car+0x124,r.read(GP-0x5F0C+12*tipo,4)); r.write(car+0x12C,b'\0'*4); r.write(car+0x134,bytes([tipo]))
        if nitro and t-ultn>RITMO:
            ultn=t; pts=PONTOS[nnitro%len(PONTOS)]; nnitro+=1
            r.write(fis+0xA28,struct.pack('<i',pts)); r.write(fis+0xA3C,struct.pack('<f',0.2))
        if t<ate: escreve(mask,128)
        elif manobras and alto>ALTURA:
            if noar==0: saltos+=1; noar=t
            (g,d)=GIROS[saltos%len(GIROS)]; girando=t-noar<d
            escreve(0x4200 if girando else 0x4000,*(g if girando else (128,128)))
        else:
            if noar and '--fotos' in sys.argv:
                foto(os.path.join(pasta,f'pouso{saltos}.png'))
                print('pouso',saltos,'no ar',round(t-noar,2),'giro',GIROS[saltos%len(GIROS)],flush=True)
            noar=0
            c=(t-t0)%min(3.0,RITMO)
            if poder and c<0.15: b|=0x0400
            elif poder and 0.5<c<0.65: b|=0x0100
            escreve(b,x)
        if t-tlog>0.25:
            tlog=t
            with open(log,'rb') as fh: fh.seek(ini); d=fh.read()
            ini+=len(d); buf+=d
            for m in re.finditer(rb'guest_vps=([0-9.]+)',buf[:buf.rfind(b'\n')+1]): 
                seg.append((float(m[1]),round(dist),atual))
                if float(m[1])<gravar and t-gravou>4 and ngrav<4: ngrav+=1; gravou=t; gravar=float(m[1])*0.85; escreve(0x24000,x); time.sleep(0.03); print('gravou o GS em',round(t-t0),'s,',float(m[1]),'vps',flush=True)
                if bloco:
                    n=dar[int((t-t0)/bloco)%len(dar)]; porbloco.setdefault(n,[]).append(float(m[1]))
                    if float(m[1])<50 and n not in fotos: fotos.add(n); foto(os.path.join(pasta,f'poder_{n}.png'))
            if b'[stall]' in buf: print('TRAVOU em',round(t-t0),'s, no',atual,'ultimo power-up dado',dar[(ndar-1)%len(dar)] if dar else None,'espacos',slot,'usos',usos,'premios',nnitro); fim(seg,dist,resg); return 3
            buf=buf[buf.rfind(b'\n')+1:]
            if len(r.read(car,4))<4: print('o jogo fechou'); fim(seg,dist,resg); return 4
        time.sleep(0.02)
    for n,v in sorted(porbloco.items()): print(f'  power-up {n:2}: pior {min(v):.1f} media {sum(v)/len(v):.1f}  ',*(round(x) for x in v))
    escreve(0,128); print('premios de nitro',nnitro,'manobras',saltos,'altura maxima',round(maxalto,1)); print('power-ups usados ou vencidos por tipo',dict(sorted(usos.items()))); fim(seg,dist,resg); return 0
def foto(arq): subprocess.Popen(['pwsh','-NoProfile','-File',os.path.join(os.path.dirname(os.path.abspath(__file__)),'foto.ps1'),arq],stdout=subprocess.DEVNULL)
def fim(seg,dist,resg):
    print(f'andou {dist:.0f}, reposicionou {resg}x'); v=sorted(s[0] for s in seg)
    if v: print(f'{len(v)} s: pior {v[0]}, abaixo de 58: {sum(x<58 for x in v)}, abaixo de 55: {sum(x<55 for x in v)}, media {sum(v)/len(v):.1f}')
    print('segundos ruins (vps, distancia, no):',[s for s in seg if s[0]<58][:60])
SINAL=-1
ALTURA=1.5
PONTOS=[300,800,1500,2500,4000,8000,600,20000]
# (analogico, segundos): solta antes de pousar para o carro cair reto
GIROS=[(g,d) for d in (0.15,0.3,0.5,0.8) for g in ((255,128),(128,0),(0,128),(128,255))]
RITMO=float(sys.argv[sys.argv.index("--ritmo")+1]) if "--ritmo" in sys.argv else 3
if __name__=='__main__': sys.exit(main())
