typedef struct { short h0, h2, h4, h6, h8, hA; } F;
typedef struct { char p[0x10]; F *t; } A1;
typedef struct { char p0[8]; short h8, hA; char p1[8]; short h14, h16; char p2[8]; short h20, h22; char p3[8]; short h2C, h2E; char b30; char p4[0x11]; char b42, b43, b44; char p5[2]; char b47; } S;
typedef struct { char p[0x3B0]; long l3b0; char p1[8]; long l3c0; char p2[8]; long l3d0; char p3[0x18]; long l3f0; int x3f8; char p4[0x574-0x3FC]; int x574; char p5[0x608 - 0x578]; int x608; int x60c; int x610; } G;
typedef struct { char p[0x23FA8]; int cur; } Pl;
extern G *D_001E9BA0; extern void func_0012DF70(void);
void func_001CFAA0(Pl *p, A1 *a, S *s) {
  F *t = a->t; int c = p->cur; int s610, s574, s608, s60c; G *g;
  long x = (long)s->h8 | ((long)s->hA << 14) | ((long)s->b30 << 20) | ((long)s->b42 << 26) | ((long)s->b43 << 30) | (4L << 32) | ((long)t[s->b44].h6 << 37) | ((long)t[s->b44].hA << 51) | (0x20000000L << 32);
  long z = (long)s->h14 | ((long)s->h16 << 14);
  long y = (long)(int)((s->b47 & 1) ? 1 : 0) | ((long)(int)((s->b47 & 2) ? 1 : 0) << 2);
  z = ((long)s->h20 << 20) | z | ((long)s->h22 << 34) | ((long)s->h2C << 40) | ((long)s->h2E << 54);
  g = D_001E9BA0; g->l3d0 = x; g->l3b0 = y; g->l3c0 = z; g->x3f8 = 1; g->l3f0 |= 0x10000;
  s610 = D_001E9BA0->x610; s574 = D_001E9BA0->x574; s608 = D_001E9BA0->x608; s60c = D_001E9BA0->x60c;
  D_001E9BA0->x610 = 0; D_001E9BA0->x574 = c; D_001E9BA0->x608 = 0; D_001E9BA0->x60c = 6;
  func_0012DF70();
  D_001E9BA0->x610 = s610; D_001E9BA0->x574 = s574; D_001E9BA0->x608 = s608; D_001E9BA0->x60c = s60c;
}
