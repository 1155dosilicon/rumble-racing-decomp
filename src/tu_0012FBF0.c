typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    char pad[0x1c];
    int x70, x74, x78, x7c, x80;
} S;

void func_0012FBF0(S *p, int b, int c, float f1, float f2, float f3, float f4, float f5)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0xC01800;
    if (c == 0) {
        c = 0x100;
    }
    p->xc = c;
    p->x10 = 0.0165999997f;
    p->x14 = b;
    p->x28 = f5 / 2.0f;
    p->x2c = f5;
    p->x30 = 0.0f;
    p->x34 = p->x2c * p->x10;
    p->x38 = 0.0f;
    p->x3c = f4 / 2.0f;
    p->x1c = f1;
    p->x20 = f2;
    p->x24 = 0.0f;
    p->x40 = f3;
    p->x70 = 0;
    p->x74 = 0;
    p->x78 = 0;
    p->x7c = 0;
    p->x18 = 3;
    p->x80 = 0;
    p->x50 = 1.25f;
}
