typedef struct { long long v, pad; } W; typedef struct { char p0[8]; long long a; char p1[8]; long long b; int x20; int pad; long long c; char p2[8]; long long d; char p3[8]; long long e; char p4[8]; long long f; char p5[8]; long long g; char p6[8]; long long h; char p7[8]; long long i; char p8[8]; long long j; char p9[8]; long long k; char p10[8]; char z[8]; } E;
typedef struct { char p0[0x280]; E e[2]; char q[0x584-0x400]; int x584; char r[0x598-0x588]; W s[7]; } K;
extern K *D_001E9BA0;
void func_0012D610(void) { int i; E *e;
 D_001E9BA0->s[0].v = 0x1b; D_001E9BA0->s[1].v = 0x1a; D_001E9BA0->s[2].v = 0x3b; D_001E9BA0->s[3].v = 0x50; D_001E9BA0->s[4].v = 0x53; D_001E9BA0->s[5].v = 0x51; D_001E9BA0->s[6].v = 0x52;
 for (i = 0; i < 2; i++) { e = &D_001E9BA0->e[i]; e->a = i + 0x42; e->b = i + 0x40; e->c = i + 0x4e; e->x20 = D_001E9BA0->x584; e->d = i + 0x4a; e->e = i + 0x47; e->f = i + 0x4c; e->g = i + 0x18; e->h = i + 8; e->i = i + 0x34; e->j = i + 6; e->k = i + 0x14; } }
