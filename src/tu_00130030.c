typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    char pad[0x1c];
    int x70, x74, x78, x7c, x80;
} S;

void func_00130030(S *p, int b, int c)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0x2400000;
    p->xc = 200;
    p->x10 = 0.100000001f;
    p->x14 = b;
    p->x28 = 1.25f;
    p->x2c = 2.5f;
    p->x30 = 0.125f;
    p->x34 = 0.375f;
    p->x38 = 0.785398185f;
    p->x3c = 1.57079637f;
    p->x1c = 0.0f;
    p->x20 = 0.0f;
    p->x24 = 0.0f;
    p->x40 = 0.0f;
    p->x70 = c;
    p->x74 = 0;
    p->x78 = 0;
    p->x7c = 0;
    p->x18 = 5;
    p->x80 = 0;
    p->x50 = 3.125f;
}
