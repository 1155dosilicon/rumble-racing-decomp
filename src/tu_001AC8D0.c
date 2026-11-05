typedef struct {char p[0xB0];int id;} V;extern int D_001F3618,D_001F3614;extern V * volatile D_001F3610;void func_001AC910(int);
void func_001AC8D0(int a,V *v){D_001F3618=a;if(a==-1){D_001F3614=-1;D_001F3610=0;}else if(v){D_001F3610=v;D_001F3614=D_001F3610->id;}func_001AC910(0x14);}
