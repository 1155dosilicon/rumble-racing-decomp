typedef union {
    float f;
    int i;
} FI;

typedef struct {
    char pad[0x20];
    FI v20[4];
    int x30;
    unsigned int x34;
} S;

inline void vu_step(FI *p, FI *b, FI *c, float dt, FI *out)
{
    asm {
        lqc2 vf9, 0x0(b)
        mfc1 t0, dt
        lqc2 vf13, 0x0(p)
        qmtc2.ni t0, vf11
        lqc2 vf14, 0x0(c)
        vaddax.xyzw ACC, vf13, vf0x
        vmaddx.xyzw vf15, vf9, vf11x
        vmax.xyzw vf16, vf15, vf14
        vmini.xyzw vf17, vf15, vf14
        sqc2 vf16, 0x0(out)
        sqc2 vf17, 0x10(out)
    }
}

void func_00131A50(S *s, FI *b, FI *c, float dt)
{
    FI tmp[8];
    FI *p = s->v20;
    unsigned int flags;

    vu_step(p, b, c, dt, tmp);
    flags = s->x34;
    if (b[0].i < 0) {
        p[0].f = tmp[0].f;
    } else if (b[0].i != 0) {
        p[0].f = tmp[4].f;
    }
    if (b[1].i < 0) {
        p[1].f = tmp[1].f;
    } else if (b[1].i != 0) {
        p[1].f = tmp[5].f;
    }
    if (b[2].i < 0) {
        p[2].f = tmp[2].f;
    } else if (b[2].i != 0) {
        p[2].f = tmp[6].f;
    }
    if (b[3].i < 0) {
        p[3].f = tmp[3].f;
    } else if (b[3].i != 0) {
        p[3].f = tmp[7].f;
    }
    if (p[0].i == c[0].i) {
        flags |= 0x10000000;
    }
    if (p[1].i == c[1].i) {
        flags |= 0x20000000;
    }
    if (p[2].i == c[2].i) {
        flags |= 0x40000000;
    }
    if (p[3].i == c[3].i) {
        flags |= 0x8000000;
    }
    s->x34 = flags;
}
