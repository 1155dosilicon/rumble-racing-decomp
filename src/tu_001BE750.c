typedef struct {
    unsigned long b : 1;
} B;

typedef struct {
    long x0;
    char p0[0x24 - 0x8];
    B b24;
    char p1[0xA0 - 0x2C];
    long xA0;
    char p2[0xB0 - 0xA8];
    long b0;
    char p3[0xC0 - 0xB8];
} E;

typedef struct {
    int m0[16];
    unsigned char f40;
    char p0[0x50 - 0x41];
    int m50[16];
    unsigned char f90;
    char p1[0xF0 - 0x91];
    int mF0[16];
    unsigned char f130;
    char p2[0x280 - 0x131];
    E e[2];
    char p3[0x570 - 0x400];
    char *x570;
    int x574;
    char p4[0x588 - 0x578];
    int x588;
    int x58c;
    long x590;
    char p5[0x5A0 - 0x598];
    B b5a0;
    char p6[0x600 - 0x5A8];
    long x600;
    int x608;
    int x60c;
    int x610;
    int x614;
} G;

typedef struct {
    int m0[16];
    char p0[0x80 - 0x40];
    int m80[16];
    char p1[0x100 - 0xC0];
    int m100[16];
    char p2[0x2C0 - 0x140];
    int x2c0;
    char p3[0x5B4 - 0x2C4];
    int x5b4;
    float x5b8;
} Arg;

extern G *D_001E9BA0;
extern void func_0012C1B0(int);
extern void func_0012C270(int, float);
extern void func_00154E30(Arg *, int *);
extern void func_00155B60(Arg *, int);
extern void func_0012DDA0(Arg *);
extern void func_0012DF70(void);
extern void func_0012C340(int, int);

inline int F(float f) {
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

inline void mtx_ident(int *m) {
    asm {
        .set noreorder
        pand t0, zero, zero
        lui t0, 0x3F80
        sq t0, 0x0(m)
        pextlw t0, t0, zero
        sq t0, 0x10(m)
        pextlw t1, zero, t0
        sq t1, 0x20(m)
        pextlw t1, t0, zero
        sq t1, 0x30(m)
        .set reorder
    }
}

inline void mtx_copy(int *d, int *s) {
    asm {
        .set noreorder
        lq t0, 0x0(s)
        lq t1, 0x10(s)
        sq t0, 0x0(d)
        lq t0, 0x20(s)
        sq t1, 0x10(d)
        lq t1, 0x30(s)
        sq t0, 0x20(d)
        sq t1, 0x30(d)
        .set reorder
    }
}

inline void set_e0(long v) {
    E *e = D_001E9BA0->e;
    e->x0 = v;
    e->b0 |= 0x40000;
    e++;
    e->x0 = v;
    e->b0 |= 0x40000;
}

inline void set_e24(int v) {
    E *e = D_001E9BA0->e;
    e->b24.b = v;
    e->b0 |= 0x1000;
    e++;
    e->b24.b = v;
    e->b0 |= 0x1000;
}

inline long make_tex1(long a, float b) {
    long k = (long)F(16.0f * b) << 32;
    return k | ((a << 19) | 0xC);
}

inline void set_tex1(long v) {
    G *g = D_001E9BA0;
    g->e[0].xA0 = v | 0x160;
    g->e[0].b0 |= 0x4000;
}

void func_001BE750(Arg *s0) {
    int *m;
    G *g;
    int n;

    func_0012C1B0(1);
    func_0012C270(2, 0.0f);
    func_00154E30(s0, &s0->x2c0);

    m = s0->m0;
    if (m == 0) {
        mtx_ident(D_001E9BA0->m0);
    } else {
        mtx_copy(D_001E9BA0->m0, m);
    }
    D_001E9BA0->x600 |= 1;
    if (D_001E9BA0->f40 != 1) {
        D_001E9BA0->f40 = 1;
        D_001E9BA0->x600 |= 1;
    }

    m = s0->m80;
    if (m == 0) {
        mtx_ident(D_001E9BA0->m50);
    } else {
        mtx_copy(D_001E9BA0->m50, m);
    }
    D_001E9BA0->x600 |= 2;
    if (D_001E9BA0->f90 != 1) {
        D_001E9BA0->f90 = 1;
        D_001E9BA0->x600 |= 2;
    }

    m = s0->m100;
    if (m == 0) {
        mtx_ident(D_001E9BA0->mF0);
    } else {
        mtx_copy(D_001E9BA0->mF0, m);
    }
    D_001E9BA0->x600 |= 8;
    if (D_001E9BA0->f130 != 1) {
        D_001E9BA0->f130 = 1;
        D_001E9BA0->x600 |= 8;
    }

    func_00155B60(s0, 0);
    func_0012DDA0(s0);

    set_e0(0x48);
    set_e24(1);

    D_001E9BA0->x590 = 0x48;
    D_001E9BA0->b5a0.b = 0;
    D_001E9BA0->x600 |= 0x20000;
    D_001E9BA0->x58c = 0;
    D_001E9BA0->x600 |= 0x200;
    D_001E9BA0->x588 = 0;
    D_001E9BA0->x600 |= 0x100;
    D_001E9BA0->x600 |= 0x80000000L;

    set_tex1(make_tex1(s0->x5b4, s0->x5b8));

    func_0012DF70();
    g = D_001E9BA0;
    n = g->x608;
    if (n) {
        func_0012C340(g->x574, n);
        D_001E9BA0->x610 += D_001E9BA0->x608;
        D_001E9BA0->x574 = (int)(D_001E9BA0->x570 + D_001E9BA0->x614 * 160000 + D_001E9BA0->x610 * 16);
        D_001E9BA0->x608 = 0;
    }
}
