typedef struct { unsigned short h : 6; unsigned short w : 10; } K; typedef union { K k; unsigned short s; } U;
typedef struct { char p[0x3E]; unsigned short a; unsigned short b; char q[6]; } T; typedef struct { int x[3]; T *t; } S;
extern S *func_00164530(int); extern int func_00128600(S *, int);
void func_001D62F0(char *p, int w, int h) {
  U k; S *s; T *a;
  p[0] = 1; k.k.w = w >> 4; k.k.h = h >> 4;
  s = func_00164530(0);
  a = &s->t[func_00128600(s, k.s)];
  *(T **)(p + 4) = a;
  *(float *)(p + 8) = 0.5f * (0.001953125f * (float)(int)a->a);
  *(float *)(p + 0xC) = 0.5f * (0.0022321429f * (float)(int)a->b);
}
