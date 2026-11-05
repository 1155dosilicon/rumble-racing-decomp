typedef struct {
    char p0[0x2B0];
    long x2b0;
    char p1[0x2D0 - 0x2B8];
    long x2d0;
    char p2[0x330 - 0x2D8];
    long l0;
    char p3[0x370 - 0x338];
    long x370;
    char p4[0x390 - 0x378];
    long x390;
    char p5[0x3F0 - 0x398];
    long l1;
    char p6[0x570 - 0x3F8];
    char *x570;
    int x574;
    char p7[0x608 - 0x578];
    int x608;
    int x60c;
    int x610;
    int x614;
} G;

extern G *D_001E9BA0;
extern void func_0012C1B0(int);
extern void func_0012C1F0(int);
extern void func_0012C270(int, float);
extern void func_0012DF70(void);
extern void func_0012C340(int, int);

void func_001BAA00(int a0, int a1) {
    G *g;
    long v;
    int n;

    if (a1) {
        func_0012C1B0(1);
    } else {
        func_0012C1F0(0);
        func_0012C1B0(1);
    }
    func_0012C270(2, 0.0f);
    g = D_001E9BA0;
    v = (long)((a0 ? 0x700 : 0) >> 5) | 0xFF00000001080000L;
    g->x2d0 = v;
    g->l0 |= 0x400000;
    g->x390 = v;
    g->l1 |= 0x400000;
    g = D_001E9BA0;
    g->x2b0 = 0;
    g->l0 |= 0x100000000L;
    g->x370 = 0;
    g->l1 |= 0x100000000L;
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
