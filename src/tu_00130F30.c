typedef struct {
    char pad0[0xC];
    unsigned int xC;
    char pad1[0xA0 - 0x10];
    float fA0;
    float fA4;
    float fA8;
    float fAC;
} S;

typedef struct {
    char pad[0x30];
    int v30[4];
} Sub80;

typedef struct {
    char pad[0x80];
    Sub80 *p80;
} B;

unsigned int func_00127ED0(void);

inline float R(void)
{
    unsigned int r = func_00127ED0();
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

inline void qcpy(void *s, void *d)
{
    asm {
        .set noreorder
        lq t0, 0x0(s)
        sq t0, 0x0(d)
        .set reorder
    }
}

inline void vnorm3(float *s, float *d)
{
    asm {
        lqc2 vf9, 0x0(s)
        vmul.xyz vf10, vf9, vf9
        vmove.w vf11, vf9
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf11, vf9, Q
        sqc2 vf11, 0x0(d)
    }
}

inline void vmadd3(float *a, float *b, float c, float *d)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        mfc1 t0, c
        qmtc2.ni t0, vf11
        vmove.w vf12, vf9
        vaddax.xyz ACC, vf9, vf0x
        vmaddx.xyz vf12, vf10, vf11x
        sqc2 vf12, 0x0(d)
        .set reorder
    }
}

inline void vmul3(float *a, float c, float *d)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(a)
        mfc1 t0, c
        qmtc2.ni t0, vf11
        vmove.w vf12, vf9
        vmulx.xyz vf12, vf9, vf11x
        sqc2 vf12, 0x0(d)
        .set reorder
    }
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

void func_00130F30(S *s, B *b, int *m, float *v, float *p1, float *p0)
{
    float f22 = s->fA4;
    float f20 = f22 - s->fA0;
    float f21 = s->fAC - s->fA8;
    float r;
    float f0;

    if (f20 > 0.0f) {
        f22 = s->fA0 + f20 * R();
    }
    r = R();
    if (s->xC & 0x8000000) {
        r = sqrtf_inline(r);
    }
    if (f21 > 0.0f) {
        f0 = s->fA8 + f21 * r;
    } else {
        f0 = s->fAC;
    }
    qcpy(b->p80->v30, p1);
    vnorm3(p1, p0);
    vmadd3(p1, p0, f0, p1);
    vmul3(p0, f22, p0);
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
