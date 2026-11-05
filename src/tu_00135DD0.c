typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    int pad0[3];
    float v60[4];
    int x70, x74, x78, x7c, x80;
    char pad1[0x8C];
} S;

void *func_00134230(S *);

inline void vzero(float *r)
{
    asm {
        sqc2 vf0, 0x0(r)
    }
}

void func_00135DD0(int a)
{
    S s;
    s.x0 = 0;
    s.x4 = 0;
    s.x8 = 0x400000;
    s.xc = 0x33;
    s.x10 = 0.0331999995f;
    s.x14 = 0x26;
    s.x28 = 0.3125f;
    s.x2c = 0.625f;
    s.x30 = 0.0f;
    s.x34 = 0.3125f + s.x2c * s.x10;
    s.x38 = 0.0f;
    s.x3c = 3.14159274f;
    s.x1c = 0.0f;
    s.x20 = 0.0f;
    s.x24 = 0.0f;
    s.x40 = 0.0f;
    s.x70 = a;
    s.x74 = 0;
    s.x78 = 0;
    s.x7c = 0;
    s.x18 = 2;
    s.x80 = 0;
    s.x50 = 1.25f;
    vzero(s.v60);
    func_00134230(&s);
}
