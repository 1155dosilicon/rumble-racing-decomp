typedef struct {
    unsigned char b : 1;
} B;

typedef struct {
    char p0[0x2A4];
    B b0;
    char p1[0x330 - 0x2A5];
    long l0;
    char p2[0x364 - 0x338];
    B b1;
    char p3[0x3F0 - 0x365];
    long l1;
    char p4[0x570 - 0x3F8];
    char *x570;
    int x574;
    char p5[0x608 - 0x578];
    int x608;
    int x60c;
    int x610;
    int x614;
} G;

typedef struct {
    char pad[0x2344];
    int x2344;
} H;

extern H *D_001EB0A8;
extern void *D_001F26E0;
extern G *D_001E9BA0;

void func_0012C1B0(int);
void func_0012C270(int, float);
void func_001561E0(void);
void func_00156140(void);
void func_00156190(void);
void func_00156210(void);
void func_001718F0(void *);
void func_00149850(void);
void func_00153850(void);
void func_001A9DB0(void);
void func_001AB380(void);
void func_001B9A20(void);
void func_00173C70(void);
void func_001C0410(void);
void func_001C2DD0(void);
void func_001CDC60(void);
void func_001D7B00(void);
void func_0012DF70(void);
void func_0012C340(int, int);

void func_00135780(void)
{
    G *g;
    int n;

    func_0012C1B0(D_001EB0A8->x2344 - 1);
    func_0012C270(2, 0.0f);
    func_001561E0();
    func_00156140();
    func_00156190();
    func_00156210();
    if (D_001F26E0 != 0) {
        func_001718F0(D_001F26E0);
    }
    func_00149850();
    func_00153850();
    func_001A9DB0();
    func_001AB380();
    func_001B9A20();
    func_00173C70();
    func_001C0410();
    func_001C2DD0();
    func_001CDC60();
    func_001D7B00();
    g = D_001E9BA0;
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
