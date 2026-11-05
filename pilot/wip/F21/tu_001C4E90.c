typedef struct {
    long long pad0[8];
    long long x40;
    long long pad48[3];
    long long x60;
    long long pad68[7];
    long long xA0;
    long long padA8;
    unsigned long long xB0;
    long long padB8;
} Ctx;

typedef struct {
    char pad0[0x280];
    Ctx ctx[2];
    char pad400[0x170];
    int x570;
    int x574;
    char pad578[0x90];
    int x608;
    int pad60C;
    int x610;
    int x614;
} G;

typedef struct {
    char pad[0x5B4];
    int x5B4;
    float x5B8;
} P;

extern short D_001EF380;
extern G *D_001E9BA0;

void func_0012C1B0(int);
void func_0012C270(int, float);
void func_0012DF70(void);
void func_0012C340(int, int);

inline int ftoi(float f)
{
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

void func_001C4E90(P *p)
{
    long long v;
    Ctx *c;
    G *g;
    int y;

    func_0012C1B0(0);
    func_0012C270(1, 0.0f);
    g = D_001E9BA0;
    v = ((long long)(0x7900 + ((D_001EF380 == 0) << 3)) << 32) | 0x7000;
    g->ctx[0].x60 = v;
    g->ctx[0].xB0 |= 0x800000;
    c = &g->ctx[1];
    c->x60 = v;
    c->xB0 |= 0x800000;
    y = ftoi(16.0f * p->x5B8);
    D_001E9BA0->ctx[0].xA0 = ((long long)y << 32) | ((long long)p->x5B4 << 19) | 0xC | 0x160;
    D_001E9BA0->ctx[0].xB0 |= 0x4000;
    y = ftoi(16.0f * p->x5B8);
    g = D_001E9BA0;
    g->ctx[1].xA0 = ((long long)y << 32) | ((long long)p->x5B4 << 19) | 0x160;
    g->ctx[1].xB0 |= 0x4000;
    g = D_001E9BA0;
    g->ctx[0].x40 = 0x5180A;
    g->ctx[0].xB0 |= 0x2000000;
    c = &g->ctx[1];
    c->x40 = 0x5180A;
    c->xB0 |= 0x2000000;
    func_0012DF70();
    g = D_001E9BA0;
    if (g->x608 != 0) {
        func_0012C340(g->x574, g->x608);
        D_001E9BA0->x610 += D_001E9BA0->x608;
        D_001E9BA0->x574 = D_001E9BA0->x570 + D_001E9BA0->x614 * 160000 + D_001E9BA0->x610 * 16;
        D_001E9BA0->x608 = 0;
    }
    func_0012C1B0(1);
    func_0012C270(1, 0.0f);
    g = D_001E9BA0;
    g->ctx[0].x40 = 0x5180B;
    g->ctx[0].xB0 |= 0x2000000;
    c = &g->ctx[1];
    c->x40 = 0x5180B;
    c->xB0 |= 0x2000000;
    func_0012DF70();
    g = D_001E9BA0;
    if (g->x608 != 0) {
        func_0012C340(g->x574, g->x608);
        D_001E9BA0->x610 += D_001E9BA0->x608;
        D_001E9BA0->x574 = D_001E9BA0->x570 + D_001E9BA0->x614 * 160000 + D_001E9BA0->x610 * 16;
        D_001E9BA0->x608 = 0;
    }
}
