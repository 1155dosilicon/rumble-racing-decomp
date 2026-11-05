typedef struct { unsigned short a:6, b:10; } Bf; typedef union { Bf f; unsigned short u; } U;
typedef struct { long long data, addr; } __attribute__((aligned(16))) GA;
typedef struct { int x0, x4; char x8, x9; char p[6]; GA a, b; void *x30; char z[0xc]; } Ent;
typedef struct { char p[8]; short x8, xa; char q[0x24]; char x30; char r[0x11]; char x42, x43, x44; char s[3]; } Rec;
typedef struct { char p[6]; short x6; char q[2]; short xa; } Cl;
typedef struct { char p[0xc]; Rec *t; Cl *cl; } M;
extern Ent D_001E9BB0[16]; extern int D_001EA2F0; extern unsigned char D_001F21BE; void func_00155FB0(void); int func_00128600(M *, int);
void func_0012EB50(M *m) { int i; Ent *e; U u; GA g; Rec *r; func_00155FB0(); e = D_001E9BB0;
 for (i = 0; i < D_001EA2F0; i++) {
  if (!D_001F21BE || e->x9) {
    u.f.b = e->x0 >> 4; u.f.a = e->x4 >> 4; r = &m->t[func_00128600(m, u.u)]; e->x30 = r; g.addr = 6;
    g.data = 0x2000000000000000LL | ((long long)m->cl[r->x44].xa << 51 | ((long long)m->cl[r->x44].x6 << 37 | (((long long)r->x43 << 30 | ((long long)r->x42 << 26 | ((long long)r->x30 << 20 | ((long long)r->x8 | (long long)r->xa << 14)))) | (long long)e->x8 << 34)));
    e->a = g; g.addr = 0x14; g.data = 0x20; e->b = g; }
  else { e->x30 = 0; *(__int128 *)&e->a = 0; *(__int128 *)&e->b = 0; }
  e++; } }
