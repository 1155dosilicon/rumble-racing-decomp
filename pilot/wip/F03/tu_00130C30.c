typedef struct {
    char pad0[0xC];
    unsigned int xC;
    char pad1[0xA0 - 0x10];
    float fA0;
    float fA4;
    float fA8;
    float fAC;
    float fB0;
    float fB4;
} S;

extern float *D_001F2044;

unsigned int func_00127ED0(void);

inline float R1(unsigned int r)
{
    float f;
    asm {
        sll r, r, 9
        srl r, r, 9
        lui t0, 0x3F80
        or r, r, t0
        mtc1 r, f
        mtc1 t0, f4
        nop
        sub.s f, f, f4
    }
    return f;
}

inline int F(float f)
{
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

inline float sqrtf_inline(float x)
{
    float r;
    asm {
        .set noreorder
        nop
        nop
        sqrt.s r, x
        .set reorder
    }
    return r;
}

inline void vadd(float *a, float *b, float *d)
{
    asm {
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vadd.xyzw vf10, vf9, vf10
        sqc2 vf10, 0x0(d)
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

inline void apply_mtx3(float *v, float *d)
{
    asm {
        lqc2 vf9, 0x0(v)
        vmove.w vf10, vf9
        vmulax.xyz ACC, vf1, vf9x
        vmadday.xyz ACC, vf2, vf9y
        vmaddz.xyz vf10, vf3, vf9z
        sqc2 vf10, 0x0(d)
    }
}

void func_00130C30(S *s, int *m, float *v, float *p1, float *p0)
{
    unsigned int r = func_00127ED0();
    float f21;
    float f20;
    float f22;
    float dA0;
    float dA8;
    float r1, a1, a2;
    int idx;
    float y1, cos2, sin1, cos1, f4, sin2, f6, y0;

    f22 = s->fB4 - s->fB0;
    f20 = s->fA4;
    dA0 = f20 - s->fA0;
    dA8 = s->fAC - s->fA8;
    if (dA0 > 0.0f) {
        f20 = s->fA0 + dA0 * R1(r);
    }
    r = (r >> 16) | (r << 16);
    r1 = R1(r);
    if (s->xC & 0x8000000) {
        r1 = sqrtf_inline(r1);
    }
    if (dA8 > 0.0f) {
        f21 = s->fA8 + dA8 * r1;
    } else {
        f21 = s->fAC;
    }
    r = func_00127ED0();
    a1 = 6.283185482f * R1(r);
    {
        float *tab = D_001F2044;
        idx = F(2607.594482f * a1);
        sin1 = tab[idx & 0x3FFF];
        cos1 = tab[(idx + 0x1000) & 0x3FFF];
    }
    r = (r >> 16) | (r << 16);
    if (f22 > 0.0f) {
        a2 = s->fB0 + f22 * R1(r);
    } else {
        a2 = s->fB4;
    }
    {
        float *tab = D_001F2044;
        idx = F(2607.594482f * a2);
        sin2 = tab[idx & 0x3FFF];
        y1 = f21 * sin2;
        dA8 = tab[(idx + 0x1000) & 0x3FFF];
    }
    sin2 = f20 * sin2;
    f4 = f21 * dA8;
    f6 = f20 * dA8;
    p1[0] = f4 * cos1;
    p1[1] = y1;
    p1[2] = f4 * sin1;
    p1[3] = 1.0f;
    p0[0] = f6 * cos1;
    p0[1] = sin2;
    p0[2] = f6 * sin1;
    p0[3] = 0.0f;
    if (v != 0) {
        vadd(v, p0, p0);
    }
    if (m != 0) {
        load_mtx(m);
        apply_mtx3(p1, p1);
        apply_mtx3(p0, p0);
    }
}
