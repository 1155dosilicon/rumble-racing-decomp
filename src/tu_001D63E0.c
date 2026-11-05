typedef int V[4];
typedef struct N { struct N *a; struct N *b; char p[0x98]; int vv[4]; float x; float xb4; int xb4i; } N; typedef struct { N *t; N *f; N *h; int n; int x10; int x14; } O;
typedef struct { char p[0x50]; V a; V b; float x70; float x74; char q[8]; float x80; } A;
extern void func_00120330(void *, void *, int);
inline void vsub(V *r, V *y, V *x) { asm { lqc2 vf9, 0(x); lqc2 vf10, 0(y); vsub.xyzw vf10, vf9, vf10; sqc2 vf10, 0(r) } }
inline void vmul(V *r, V *a, float f) { asm { .set noreorder; lqc2 vf9, 0(a); mfc1 t0, f; qmtc2.ni t0, vf11; vmulx.xyzw vf12, vf9, vf11x; sqc2 vf12, 0(r) } }
void func_001D63E0(O *o, A *a) {
  N *n = o->h; float f;
  if (n) {
  if (n == n->a) { o->h = 0; } else { if (n == o->h) o->h = n->a; n->b->a = n->a; n->a->b = n->b; n->b = n; n->a = n; }
  o->x14--;
  if (o->f) { n->a = o->f; n->b = o->f->b; if (o->f->b) o->f->b->a = n; o->f->b = n; }
  o->f = n; o->x10++;
  func_00120330((char *)n + 0x10, a, 0x90);
  *(int *)((char *)n + 0xB4) = 0;
  f = 1.0f / a->x80;
  *(float *)((char *)n + 0xB0) = f * (a->x74 - a->x70);
  vsub((V *)((char *)n + 0xA0), &a->a, &a->b);
  vmul((V *)((char *)n + 0xA0), (V *)((char *)n + 0xA0), f);
  }
}
