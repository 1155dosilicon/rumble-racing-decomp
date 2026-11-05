typedef struct { unsigned short h : 6; unsigned short w : 10; } K; typedef union { K k; unsigned short s; } U;
typedef struct { char p[0x3E]; unsigned short a; unsigned short b; char q[6]; } T; typedef struct { int x[3]; T *t; } S;
typedef struct { char p[0x5F0]; float f; int x[2]; float a; float b; T *t; } P;
extern S *func_00164530(int); extern int func_00128600(S *, int); extern void func_001D62F0(char *, int, int);
void func_001D4BC0(P *p, int w, int h, float f) {
  U k; S *s;
  p->f = f; k.k.w = w >> 4; k.k.h = h >> 4;
  s = func_00164530(0);
  p->t = &s->t[func_00128600(s, k.s)];
  p->a = 1.25f * (0.7f * (0.5f * (0.001953125f * (float)(int)p->t->a)));
  p->b = 1.25f * (0.75f * (0.5f * (0.0022321429f * (float)(int)p->t->b)));
  func_001D62F0((char *)p + 0x540, w, h);
}
