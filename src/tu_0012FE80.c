typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    char pad[0x1c];
    int x70, x74, x78, x7c, x80;
} S;

void func_0012FE80(S *p, int b, int c, int d, float f1, float f2, float f3, float f4)
{
    p->x0 = 3;
    p->x4 = 0;
    p->x8 = 0x8080000;
    p->xc = 0x40;
    p->x10 = 0.0f;
    p->x14 = b;
    p->x28 = f1 / 4.0f;
    p->x2c = f1;
    p->x30 = 0.0625f;
    p->x34 = 0.25f;
    p->x38 = f2;
    p->x3c = f3;
    p->x1c = 0.0f;
    p->x20 = 0.0f;
    p->x24 = 0.0f;
    p->x40 = f4;
    p->x70 = c;
    p->x74 = 0;
    p->x78 = 0;
    p->x7c = 0;
    p->x44 = 3.14159274f;
    p->x48 = 1.04719758f;
    p->x4c = 0.448798954f;
    p->x18 = 0;
    p->x80 = d;
    p->x50 = 3.125f;
}
