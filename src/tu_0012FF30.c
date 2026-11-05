typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    char pad[0x1c];
    int x70, x74, x78, x7c, x80;
} S;

void func_0012FF30(S *p, int b, int c)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0x8081000;
    p->xc = 600;
    p->x10 = 0.0500000007f;
    p->x14 = b;
    p->x28 = 0.445681989f;
    p->x2c = 1.52689803f;
    p->x30 = 0.125f;
    p->x34 = 0.75f;
    p->x38 = 1.17809725f;
    p->x3c = 1.57079637f;
    p->x1c = 0.0f;
    p->x20 = 0.0f;
    p->x24 = 0.0f;
    p->x40 = 3.14159274f;
    p->x70 = c;
    p->x74 = 0;
    p->x78 = 0;
    p->x7c = 0;
    p->x18 = 4;
    p->x80 = 0;
    p->x50 = 3.125f;
}
