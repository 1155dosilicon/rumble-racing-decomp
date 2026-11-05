typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    char pad[0x1c];
    int x70, x74, x78, x7c, x80;
} S;

void func_001300D0(S *, int);

void func_0012FB80(S *p, int b, int c, float f1, float f2)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0x200000;
    p->xc = c;
    p->x28 = 0.0f;
    p->x2c = f1;
    p->x30 = 0.0f;
    p->x34 = f2;
    p->x38 = 0.0f;
    p->x3c = 1.57079637f;
    p->x1c = 0.0f;
    p->x20 = 0.0f;
    p->x24 = 0.0f;
    p->x40 = 0.0f;
    p->x70 = 0;
    p->x74 = 0;
    p->x78 = 0;
    p->x7c = 0;
    p->x10 = 0.0f;
    p->x14 = 0;
    p->x18 = 0;
    p->x80 = 0;
    p->x50 = 1.25f;
    func_001300D0(p, b);
}
