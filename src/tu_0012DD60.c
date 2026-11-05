typedef struct { char p[0x7f0]; int v; char q[0xc]; } B;
typedef struct { char p0[0x330]; unsigned long long a; char p1[0x3f0-0x338]; unsigned long long b; char p2[0x570-0x3f8]; void *x570; int x574; B *x578; int x57c, x580; char p3[0x600-0x584]; unsigned long long c; char p4[8]; int x610, x614; } K;
extern K *D_001E9BA0; extern int *D_001E9AB8;
void func_00121230(void *); void func_0012DF20(void);
void func_0012DD60(void) { func_00121230(D_001E9BA0->x578); D_001E9BA0->x578 = 0; func_00121230(D_001E9BA0->x570); D_001E9BA0->x570 = 0; }
