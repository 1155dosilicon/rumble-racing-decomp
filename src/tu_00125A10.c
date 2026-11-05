typedef struct { int x0, x4, x8; } T;
typedef struct { int n; T t[1]; } TT;
typedef struct { char p[0x2c]; TT *x2c; char q[0xa8]; } E;
typedef struct { short x0, x2, x4; short p6; int x8; } S;
typedef struct { int x0; char p[0x1c]; int x20, x24; } H;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern S D_001EFDC0[0x4D];
void func_00127B10(H *);
TT *func_00127D30(int, int, int, int);
void func_00125A10(H *h)
{
    E *e = &D_001EF9E0[D_001EF9DC];
    int i, n;
    S *s;
    T *t;
    func_00127B10(h);
    e->x2c = func_00127D30(h->x0, h->x24, 0x74544F53, h->x20);
    ((H **)e->x2c)[-1] = h;
    s = D_001EFDC0;
    for (i = 0; i < 0x4D; i++, s++) {
        s->x0 = 0;
        s->x2 = 0;
        s->x4 = -1;
        s->x8 = -10000;
    }
    t = e->x2c->t;
    for (i = 0; i < e->x2c->n; i++) {
        t->x4 /= 0x6000;
        if (t->x8 >= 0 && t->x8 < 0x4D) {
            s = &D_001EFDC0[t->x8];
            n = s->x2;
            if (n == 0) {
                s->x0 = i;
            }
            s->x2 = n + 1;
        }
        t++;
    }
}
