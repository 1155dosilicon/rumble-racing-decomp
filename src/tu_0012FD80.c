typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    char pad[0x1c];
    int x70, x74, x78, x7c, x80;
} S;

typedef struct {
    int x0;
    float x4;
    int x8;
    int xc;
} B;

extern unsigned char D_001F21BE;
void func_001300D0(S *, int);

void func_0012FD80(S *p, B *b, int c, int d, int e, float f1, float f2)
{
    p->x0 = 0;
    p->x4 = 0;
    if (D_001F21BE != 0) {
        p->x8 = 0x80000;
    } else {
        p->x8 = 0x80400;
    }
    p->xc = 30;
    p->x10 = 0.0165999997f;
    p->x14 = -1;
    p->x28 = b->x4 / 2.0f;
    p->x2c = b->x4;
    p->x30 = 0.0f;
    p->x34 = 0.0625f + p->x2c * p->x10;
    p->x38 = 0.0f;
    p->x3c = 0.0490873866f;
    p->x1c = f1;
    p->x20 = f2;
    p->x24 = 0.0f;
    p->x40 = 0.0f;
    p->x70 = c;
    p->x74 = d;
    p->x78 = e;
    p->x7c = 0;
    p->x18 = 1;
    p->x80 = 0;
    func_001300D0(p, b->x8);
    p->x50 = 0.625f;
}
