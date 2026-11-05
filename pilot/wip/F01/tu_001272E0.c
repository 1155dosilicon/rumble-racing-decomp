typedef struct { int x0; unsigned int x4; } A;
typedef struct { int x0, x4, x8, xc, x10; } F;
typedef struct { int x0; char p[0x1c]; int x20, x24; } H;
extern volatile int D_001F0184;
extern F * volatile D_001F0180;
void func_00127B10(H *);
F *func_00127DB0(int, int, int, int);
int func_00127D30(int, int, int, int);
unsigned int func_00127E70(void);
void func_001272E0(H *h)
{
    int n;
    F *f;
    int tx;
    func_00127B10(h);
    f = func_00127DB0(h->x0, h->x24, 0x7446554E, h->x20);
    tx = func_00127D30(h->x0, h->x24, 0x74455854, h->x20);
    D_001F0184 = (((A *)f)->x4 - 12) / 20;
    D_001F0180 = (F *)((char *)f + 12);
    for (n = D_001F0184, f = D_001F0180; n > 0; n--, f++) {
        f->x4 *= 20;
        if (f->x4 < 0) {
            f->x4 = -f->x4;
            f->x8 = f->x4;
        } else {
            f->x8 = func_00127E70() % (unsigned int)f->x4;
        }
        f->xc += tx;
        f->x10 += tx;
    }
}
