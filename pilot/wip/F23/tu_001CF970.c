#pragma cplusplus on
extern "C" {
typedef struct N { char p[0x60]; char d[0x1328 - 0x60]; int x1328; } N;
typedef struct Pl { char n[0x23FA8]; N *cur; } Pl;
typedef struct V { void (*f0)(void); void (*f4)(int *); int p8; void (*fc)(int *); } V;
typedef struct { char pad[0xC]; V *v; char c; char p1[0xF]; char *x20; int x24; } O;
extern O *D_001ED950; extern V D_001ED900[]; extern void func_001C0530(void);
inline void get24(O *o, int *r) { if (r) *r = o->x24; }
void func_001CF970(Pl *p, int a, int b, int c, int d) {
  N *n = p->cur; O *o = D_001ED950; char *sv; int buf[11]; int k;
  if (a < 4) { n->x1328 = 0; return; }
  get24(o, &k);
  sv = o->x20; o->x20 = n->d; o->x24 = 0x12C;
  func_001C0530();
  o->c = 1; o->v = D_001ED900;
  o->v->f0(); o->v->fc(buf);
  buf[0] = a; buf[8] = c; buf[7] = b; buf[9] = d;
  o->v->f4(buf);
  func_001C0530();
  n->x1328 = (o->x20 - n->d) / 16;
  o->x20 = sv; o->x24 = k;
}
}
