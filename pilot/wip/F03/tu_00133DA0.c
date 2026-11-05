typedef struct {
    char pad[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
} Sub80;

typedef struct {
    int v0[4];
    char pad0[0x24];
    unsigned int x34;
    char pad1[0x28];
    float f60;
    float f64;
    float f68;
    char pad2[0x14];
    Sub80 *p80;
    char pad3[0x3C];
} Elem;

typedef struct {
    int m0[12];
    int v30[4];
} Sub160;

typedef struct {
    char pad0[0xC];
    unsigned int xC;
    char pad1[0x110];
    float m120[16];
    Sub160 *p160;
    char pad2[0xC];
    int x170;
    int x174;
    int x178;
    char pad3[0x8];
    Elem *p184;
} S;

extern void *D_001F1AA0;

void func_00154E30(int, void *);
void func_00121780(void *, float, float, float);
void func_0016A910(void *, void *, void *);

inline void load_mtx(void *a)
{
    asm {
        .set noreorder
        lqc2 vf1, 0x0(a)
        lqc2 vf2, 0x10(a)
        lqc2 vf3, 0x20(a)
        lqc2 vf4, 0x30(a)
        .set reorder
    }
}

inline void mul_mtx(void *d, void *b)
{
    asm {
        .set noreorder
        lqc2 vf5, 0x0(b)
        lqc2 vf6, 0x10(b)
        lqc2 vf7, 0x20(b)
        lqc2 vf8, 0x30(b)
        vcallms 0x0
        vnop
        .set reorder
        sqc2 vf9, 0x0(d)
        sqc2 vf10, 0x10(d)
        sqc2 vf11, 0x20(d)
        sqc2 vf12, 0x30(d)
    }
}

inline void qcpy(void *d, void *s)
{
    asm {
        .set noreorder
        lq t0, 0x0(s)
        sq t0, 0x0(d)
        .set reorder
    }
}

inline void copy4q(void *d, void *s)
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

inline void vadd(void *d, void *a, void *b)
{
    asm {
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vadd.xyzw vf10, vf9, vf10
        sqc2 vf10, 0x0(d)
    }
}

inline void apply_mtx4(void *d, void *v)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(v)
        vmulax.xyzw ACC, vf1, vf9x
        vmadday.xyzw ACC, vf2, vf9y
        vmaddaz.xyzw ACC, vf3, vf9z
        vmaddw.xyzw vf10, vf4, vf9w
        sqc2 vf10, 0x0(d)
        .set reorder
    }
}

void func_00133DA0(S *s)
{
    float m80[16];
    float mC0[16];
    float m100[16];
    float v140[4];
    int idx;
    int i;
    Elem *e;

    if (s->xC & 0x1008000) {
        return;
    }
    if (s->x178 <= 0) {
        return;
    }
    if (s->xC & 0x20000) {
        if (s->p160 != 0) {
            if (s->xC & 0x80000) {
                load_mtx(s->m120);
                mul_mtx(m80, s->p160);
                func_00154E30(0, m80);
            } else if (s->xC & 0x40000) {
                qcpy(&m80[0], &s->m120[0]);
                qcpy(&m80[4], &s->m120[4]);
                qcpy(&m80[8], &s->m120[8]);
                vadd(&m80[12], s->p160->v30, &s->m120[12]);
                m80[15] = 1.0f;
                func_00154E30(0, m80);
            } else {
                copy4q(m80, s->m120);
                func_00154E30(0, m80);
            }
        } else {
            copy4q(m80, s->m120);
            func_00154E30(0, m80);
        }
    } else {
        func_00154E30(0, 0);
    }
    idx = s->x170;
    i = 0;
    while (i < s->x178) {
        e = &s->p184[idx];
        if ((e->x34 & 0x4000000) == 0) {
            func_00121780(mC0, e->f60, e->f64, e->f68);
            qcpy(&mC0[12], e->v0);
            if (s->xC & 0x4000) {
                v140[0] = -e->p80->f30;
                v140[1] = -e->p80->f34;
                v140[2] = -e->p80->f38;
                v140[3] = e->p80->f3C;
                load_mtx(mC0);
                apply_mtx4(&mC0[12], v140);
            }
            if (s->xC & 0x20000) {
                load_mtx(mC0);
                mul_mtx(m100, m80);
                func_0016A910(e->p80, D_001F1AA0, m100);
            } else {
                func_0016A910(e->p80, D_001F1AA0, mC0);
            }
        }
        idx++;
        if (idx < s->x174) {
            i++;
        } else {
            idx = 0;
            i++;
        }
    }
}
