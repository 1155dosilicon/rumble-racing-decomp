typedef struct {
    char pad[0x24];
    unsigned short u24;
    short s26;
    signed char c28;
    signed char c29;
    short s2A;
    short s2C;
    short s2E;
} Sub8;

typedef struct {
    char pad[0x10];
    int *x10;
} Sub4;

typedef struct {
    int x0;
    Sub4 *x4;
    Sub8 *x8;
} P2;

typedef struct {
    char pad[0x30];
    float v30[4];
    char pad2[4];
    float f44;
} Sub80;

typedef struct {
    char pad0[0x10];
    float v10[4];
    float v20[4];
    float v30[4];
    float v40[4];
    char pad1[0x80 - 0x50];
    Sub80 *p80;
    char pad2[0xB4 - 0x84];
    int xB4;
    char pad3[0xEC - 0xB8];
    int xEC;
    unsigned int xF0;
    int xF4;
    int xF8;
    int xFC;
    int x100;
    short s104;
    short s106;
    short s108;
    short pad4;
    int x10C;
    int x110;
} Ent;

extern void func_0016D0A0(int, Ent *, P2 *, int);
extern unsigned int func_00127E70(void);
extern int *func_0014AF60(Ent *);
extern void func_00121780(float *, float, float, float);
extern float func_00162670(int *, float *, float *);

inline void vcross(float *a, float *b, float *r) {
    asm {
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vsub.w vf11, vf11, vf11
        vopmula.xyz ACC, vf9, vf10
        vopmsub.xyz vf11, vf10, vf9
        sqc2 vf11, 0x0(r)
    }
}

inline void vnorm(float *v) {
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

inline void vmul3(float *a, float c, float *d) {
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

inline void vadd(float *a, float *b, float *d) {
    asm {
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vadd.xyzw vf10, vf9, vf10
        sqc2 vf10, 0x0(d)
    }
}

inline void vmat4_load(float *m) {
    asm {
        .set noreorder
        lqc2 vf1, 0x0(m)
        lqc2 vf2, 0x10(m)
        lqc2 vf3, 0x20(m)
        lqc2 vf4, 0x30(m)
        .set reorder
    }
}

inline void vmat4_apply(float *dst, float *v) {
    asm {
        .set noreorder
        lqc2 vf9, 0x0(v)
        vmulax.xyzw ACC, vf1, vf9x
        vmadday.xyzw ACC, vf2, vf9y
        vmaddaz.xyzw ACC, vf3, vf9z
        vmaddw.xyzw vf10, vf4, vf9w
        sqc2 vf10, 0x0(dst)
        .set reorder
    }
}

int func_001BD7D0(Ent *e, P2 *p2, int p3) {
    Sub8 *s0;
    float ang;
    float y;
    int v;
    int *r;

    func_0016D0A0(2, e, p2, p3);
    s0 = p2->x8;
    if (p2->x4 != 0) {
        if (p2->x4->x10 != 0) {
            e->xEC = *p2->x4->x10;
        } else {
            e->xEC = 0;
        }
    } else {
        e->xEC = 0;
    }

    if (s0->s26 < 0) {
        ang = 0.0015339808f * (float)(func_00127E70() & 0xFFF);
    } else {
        ang = 0.0015339808f * (float)s0->s26;
    }

    e->xF0 = s0->u24;
    e->xF8 = 0;
    e->xFC = s0->c28;
    e->x100 = s0->c29;
    v = s0->s2A;
    if (v < 0) v = 0;
    e->s104 = v;
    v = s0->s2C;
    if (v < 0) v = 0;
    e->s106 = v;
    v = s0->s2E;
    if (v < 0) v = 0;
    e->s108 = v;

    r = func_0014AF60(e);
    if (r != 0 && (*r & 0x10)) {
        e->xF0 |= 0x38;
    }

    func_00121780(e->v10, ang, 0.0f, 0.0f);
    if ((s0->u24 & 1) && e->p80 != 0) {
        y = func_00162670(&e->xB4, e->v40, e->v20);
        if (e->xB4 != 0) {
            float sp50[4];
            float sp60[4];
            float *v10 = e->v10;
            float *v20 = e->v20;
            float *v30 = e->v30;
            vcross(v10, v20, v30);
            vnorm(v30);
            vcross(v20, v30, v10);
            e->v40[1] = y;
            vmul3(v20, e->p80->f44, sp60);
            vadd(sp60, e->v40, e->v40);
            sp50[0] = -e->p80->v30[0];
            sp50[1] = -e->p80->v30[1];
            sp50[2] = -e->p80->v30[2];
            sp50[3] = e->p80->v30[3];
            vmat4_load(v10);
            vmat4_apply(e->v40, sp50);
        }
    } else {
        func_00121780(e->v10, ang, 0.0f, 0.0f);
    }

    e->xF4 = 0;
    e->x10C = 0;
    e->x110 = 0;
    return 0;
}
