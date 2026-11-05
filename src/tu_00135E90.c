typedef struct {
    char pad[0x120];
    int v120[4];
    int v130[4];
    float v140[4];
} Sub0;

typedef struct {
    Sub0 *s0;
    float f4;
    void *x8;
    int xc;
    int m10[4][4];
} A;

typedef struct {
    char pad[0xC0];
    float fC0;
    float fC4;
    float fC8;
    float fCC;
    int vD0[4];
} SubC;

typedef struct {
    int x0, x4, x8;
    SubC *sc;
    char pad[0x9E4];
    unsigned int x9F4;
} B;

unsigned int func_00127E70(void);
void func_001AA670(void *, float *, float *);

inline float R(void)
{
    unsigned int r = func_00127E70();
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

inline float fabsf_inline(float x)
{
    float r;
    asm {
        abs.s r, x
    }
    return r;
}

inline void vnorm(float *v)
{
    asm {
        lqc2 vf9, 0x0(v)
        vmul.xyzw vf10, vf9, vf9
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vaddw.x vf10, vf10, vf10w
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyzw vf11, vf9, Q
        sqc2 vf11, 0x0(v)
    }
}

inline void vcross(int *a, float *b, int *r)
{
    asm {
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vsub.w vf11, vf11, vf11
        vopmula.xyz ACC, vf9, vf10
        vopmsub.xyz vf11, vf10, vf9
        sqc2 vf11, 0x0(r)
    }
}

inline void copy3q(int *d, int *s)
{
    asm {
        .set noreorder
        lq t0, 0x0(s)
        lq t1, 0x10(s)
        sq t0, 0x0(d)
        lq t0, 0x20(s)
        sq t1, 0x10(d)
        sq t0, 0x20(d)
        .set reorder
    }
}

inline void mtx_ident(int *m)
{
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

inline void qcpy(int *d, int *s)
{
    asm {
        .set noreorder
        lq t0, 0x0(s)
        sq t0, 0x0(d)
        .set reorder
    }
}

inline void vzero(float *v)
{
    asm {
        sqc2 vf0, 0x0(v)
    }
}

void func_00135E90(A *a, B *b, float dt)
{
    if (b != 0) {
        if (a->s0 != 0) {
            float f = fabsf_inline(b->sc->fC4);
            asm { .set reorder }
            if (f < 0.899999976f) {
                a->s0->v140[0] = b->sc->fC0;
                a->s0->v140[2] = b->sc->fC8;
                a->s0->v140[1] = 0.0f;
                a->s0->v140[3] = 0.0f;
                vnorm(a->s0->v140);
                vcross(a->s0->v130, a->s0->v140, a->s0->v120);
            }
            copy3q(a->m10[0], a->s0->v120);
        } else {
            mtx_ident(a->m10[0]);
        }
        qcpy(a->m10[3], b->sc->vD0);
        a->f4 -= dt;
        if (a->f4 <= 0.0f) {
            a->f4 = 0.5f + 2.0f * R();
            b->x9F4 |= 0x200;
            if (a->x8 != 0) {
                float v1[4], v2[4];
                vzero(v1);
                vzero(v2);
                func_001AA670(a->x8, v1, v2);
            }
        }
    }
}
