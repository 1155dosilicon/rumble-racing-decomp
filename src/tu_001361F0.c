typedef struct {
    int v0[4];
    int v10[4];
    int v20[4];
    int v30[4];
    int v40[4];
    int v50[4];
    int v60[4];
    int v70[4];
    int v80[4];
    int v90[4];
    int mA0[12];
    float vD0[4];
    float vE0[4];
    float vF0[4];
    float v100[4];
    char pad[0x144 - 0x110];
    unsigned int x144;
} SubC;

typedef struct {
    char pad[0x130];
    int v130[4];
} Sub10;

typedef struct S S;

typedef struct Vtbl {
    int x0;
    void (*f4)(S *, struct Vtbl *, float);
} Vtbl;

struct S {
    int x0, x4, x8;
    SubC *sc;
    Sub10 *s10;
    Vtbl *vtbl;
    int x18;
    unsigned int x1C;
    char pad0[0x8F4 - 0x20];
    void *x8F4[4];
    char pad1[0x9F4 - 0x904];
    unsigned int x9F4;
    char pad2[0xA08 - 0x9F8];
    void *xA08;
    char pad3[0xA1C - 0xA0C];
    int xA1C;
    int xA20;
    int xA24;
    int xA28;
    char pad4[0xA60 - 0xA2C];
    int mA60[16];
    char pad5[0xADC - 0xAA0];
    char cADC;
    int xAE0;
    char pad6[0xB00 - 0xAE4];
    int xB00;
};

extern int D_001F0F50;

void func_00153360(void *, void *, void *, int);
void func_00139910(S *);
void func_00139A40(S *);
void func_0017F310(void *);
void func_0015F6F0(void *);

inline void qzero(int *d)
{
    asm {
        .set noreorder
        sq zero, 0x0(d)
        .set reorder
    }
}

inline void qcpy(void *s, int *d)
{
    asm {
        .set noreorder
        lq t0, 0x0(s)
        sq t0, 0x0(d)
        .set reorder
    }
}

inline void copy4q(int *s, int *d)
{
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

inline void vadd(float *r, float *a, float *b)
{
    asm {
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vadd.xyzw vf10, vf9, vf10
        sqc2 vf10, 0x0(r)
    }
}

inline void load_mtx(int *m)
{
    asm {
        lqc2 vf1, 0x0(m)
        lqc2 vf2, 0x10(m)
        lqc2 vf3, 0x20(m)
        lqc2 vf4, 0x30(m)
    }
}

inline void apply_mtx(float *d, float *v)
{
    asm {
        lqc2 vf9, 0x0(v)
        vmulax.xyzw ACC, vf1, vf9x
        vmadday.xyzw ACC, vf2, vf9y
        vmaddaz.xyzw ACC, vf3, vf9z
        vmaddw.xyzw vf10, vf4, vf9w
        sqc2 vf10, 0x0(d)
    }
}

void func_001361F0(S *s)
{
    float v[4];
    int i;

    func_00153360(s->sc->vD0, s->sc->vD0, s->sc->mA0, 0);
    s->sc->vD0[1] += 0.625f;
    qzero(s->sc->v0);
    qcpy(s->sc->v10, s->sc->v20);
    qzero(s->sc->v10);
    qzero(s->sc->v40);
    if (s->sc->x144 & 0x80000000) {
        qzero(s->sc->v30);
        s->sc->x144 &= ~0x80000000;
    }
    qzero(s->sc->v80);
    qzero(s->sc->v60);
    s->xA28 = 0;
    s->x1C &= ~0x100000;
    s->sc->x144 &= ~0x40000000;
    s->x1C |= 0x40000;
    D_001F0F50 = 0;
    copy4q(s->sc->mA0, s->mA60);
    s->vtbl->f4(s, s->vtbl, 0.0f);
    vadd(v, s->sc->vE0, s->sc->vF0);
    v[3] = 1.0f;
    load_mtx(s->sc->mA0);
    apply_mtx(s->sc->v100, v);
    func_00139910(s);
    func_00139A40(s);
    func_0017F310(s->xA08);
    for (i = 0; i < 4; i++) {
        if (s->x8F4[i] != 0) {
            func_0015F6F0(s->x8F4[i]);
        }
    }
    s->xAE0 = 0;
    s->cADC = 0;
    s->x9F4 &= ~0x800;
    s->xB00 = 0;
    s->xA1C = 0;
    s->xA20 = 0;
    s->xA24 = 0;
    qcpy(s->sc->vD0, s->s10->v130);
}
