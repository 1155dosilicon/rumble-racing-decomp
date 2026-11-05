typedef struct { unsigned char b : 1; } B;
typedef struct { char p0[0x2A4]; B b0; char p1[0x330 - 0x2A5]; long l0; char p2[0x364 - 0x338]; B b1; char p3[0x3F0 - 0x365]; long l1; char p4[0x570 - 0x3F8]; char *x570; int x574; char p5[0x608 - 0x578]; int x608; int x60c; int x610; int x614; } G;
extern G *D_001E9BA0;
extern void func_0012DF70(void);
extern void func_0012C340(int, int);

void func_001BEB40(void) {
    G *g = D_001E9BA0;
    int n;
    g->b0.b = 0;
    g->l0 |= 0x1000;
    g->b1.b = 0;
    g->l1 |= 0x1000;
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
