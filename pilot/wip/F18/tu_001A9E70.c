typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V;
typedef struct { V a; V b; V c; V d; } M;
typedef struct { M *m; char pad[12]; V p; int kind; } O;
typedef struct { char pad[0x10]; O a; char pad2[8]; O b; char pad3[4]; int live; int pad4[2]; float k94; char pad5[8]; float ka0; float ka4; } T;
inline float Abs(float x) { float r; asm { abs.s r, x; } return r; }
inline void Cpy(V *d, V *a) { asm { .set noreorder; lq t0, 0(a); sq t0, 0(d); .set reorder; } }
inline void Sub(V *d, V *a, V *b) { asm { lqc2 vf9, 0(a); lqc2 vf10, 0(b); vsub.xyzw vf10, vf9, vf10; sqc2 vf10, 0(d); } }
inline void Add(V *d, V *a, V *b) { asm { .set noreorder; lqc2 vf9, 0(a); lqc2 vf10, 0(b); vadd.xyzw vf10, vf9, vf10; sqc2 vf10, 0(d); .set reorder; } }
inline void Nrm(V *d, V *a) { asm { lqc2 vf9, 0(a); vmul.xyzw vf10, vf9, vf9; vaddy.x vf10, vf10, vf10y; vaddz.x vf10, vf10, vf10z; vaddw.x vf10, vf10, vf10w; vrsqrt Q, vf0w, vf10x; vwaitq; vmulq.xyzw vf11, vf9, Q; sqc2 vf11, 0(d); } }
inline void Crs(V *d, V *a, V *b) { asm { lqc2 vf9, 0(a); lqc2 vf10, 0(b); vsub.w vf11, vf11, vf11; vopmula.xyz ACC, vf9, vf10; vopmsub.xyz vf11, vf10, vf9; sqc2 vf11, 0(d); } }
inline void Scl(V *d, V *a, float f) { asm { .set noreorder; lqc2 vf9, 0(a); mfc1 t0, f; qmtc2.ni t0, vf11; vmulx.xyzw vf12, vf9, vf11x; sqc2 vf12, 0(d); .set reorder; } }
inline void Mul(V *d, M *m, V *a) { asm { .set noreorder; lqc2 vf1, 0(m); lqc2 vf2, 0x10(m); lqc2 vf3, 0x20(m); lqc2 vf4, 0x30(m); lqc2 vf9, 0(a); vmulax.xyzw ACC, vf1, vf9x; vmadday.xyzw ACC, vf2, vf9y; vmaddaz.xyzw ACC, vf3, vf9z; vmaddw.xyzw vf10, vf4, vf9w; sqc2 vf10, 0(d); .set reorder; } }
typedef struct { V s; V t; V r; V p; V q; V n; char pad[0xC]; float k6c, k70, k74; int flags; int pad2; } E;
void func_001A9FC0(E *, float);
static void func_001A9E70(E *e, V *a, V *b, float f)
{
    V up;
    V n;
    V *pn;
    Cpy(&e->p, a);
    Sub(&e->r, b, a);
    Nrm(&n, &e->r);
    if (Abs(n.y) < 0.707f) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        up.w = 0.0f;
    } else if (Abs(n.x) < 0.707f) {
        up.x = 1.0f;
        up.y = 0.0f;
        up.z = 0.0f;
        up.w = 0.0f;
    } else {
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        up.w = 0.0f;
    }
    pn = &n;
    Crs(&e->s, &up, pn);
    Nrm(&e->s, &e->s);
    Scl(&e->s, &e->s, f);
    Crs(&e->t, pn, &e->s);
}
static void func_001AA4F0(O *o, V *a, V *b)
{
    V t;
    V *x, *y;
    switch (o->kind) {
    case 1:
        if (o->m) {
            y = &o->p;
            x = (V *)((char *)o->m + 0x30);
            Add(b, x, y);
            Add(b, b, a);
        } else {
            Add(b, &o->p, a);
        }
        break;
    case 2:
        Add(&t, &o->p, a);
        Mul(b, o->m, &t);
        break;
    case 3:
        Add(b, &o->p, a);
        break;
    case 0:
    default:
        Cpy(b, a);
        break;
    }
    b->w = 1.0f;
}
typedef struct { char pad[0x10]; O a; char pad1[4]; } XA;
typedef struct { char p0[0x10]; O a; char p1[0xC]; O b; char p2[0x4]; char p3[0x24-0x4]; } TT;
typedef struct { char pad[0x80]; E *e; int n; int live; char p2[8]; float k94; char p3[8]; float ka0; float ka4; } T2;
static E *func_001AA610(T2 *t)
{
    int i;
    for (i = 0; i < t->n; i++) {
        if (t->e[i].flags & 1) return &t->e[i];
    }
    return 0;
}
void func_001AA670(T2 *t, V *a, V *b)
{
    E *e;
    V p;
    V q;
    e = func_001AA610(t);
    if (e) {
        Cpy(&e->q, a);
        Cpy(&e->n, b);
        func_001AA4F0((O *)((char *)t + 0x10), a, &p);
        func_001AA4F0((O *)((char *)t + 0x40), b, &q);
        func_001A9E70(e, &p, &q, t->ka0);
        func_001A9FC0(e, t->ka4);
        e->k6c = t->k94;
        e->k70 = 1.0f;
        e->k74 = 0.0f;
        e->flags &= -2;
        t->live++;
    }
}
