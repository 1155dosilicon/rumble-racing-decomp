typedef struct {
    char pad0[0x90];
    float f90;
    float f94;
    int x98;
    int x9C;
    float fA0;
    float fA4;
    float fA8;
    float fAC;
    char pad1[0x150 - 0xB0];
    int x150;
} Sub4;

typedef struct {
    int x0;
    Sub4 *p4;
    int x8;
    int xC;
    int x10;
    int x14;
    float f18;
    float f1C;
    float f20;
    float f24;
    unsigned int x28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    float f40;
    float f44;
    int x48;
    int x4C;
    short s50;
    short s52;
    int x54;
} S;

int func_001AD8F0(unsigned short, void *, float, float);
unsigned int func_00127ED0(void);
void func_00131E30(Sub4 *, float);

inline float R(void)
{
    unsigned int r = func_00127ED0();
    float f;
    asm {
        sll r, r, 9
        srl r, r, 9
        lui t0, 0x3F80
        or r, r, t0
        mtc1 r, f
        mtc1 t0, f4
        nop
        sub.s f, f, f4
    }
    return f;
}

void func_001343D0(S *s, float dt)
{
    if ((s->x28 & 4) == 0) {
        if (s->x54 < 0 && s->s50 > 0) {
            s->x54 = func_001AD8F0(s->s50, &s->p4->x150, 1.0f, 1.0f);
        }
        s->f44 -= dt;
        if (s->f44 <= 0.0f) {
            float f;
            if (s->x48 == 0) {
                s->x48 = 1;
                s->f44 = s->f38 + s->f40 * R();
                s->p4->f90 = s->f30;
                s->p4->f94 = (s->f30 != 0.0f) ? 0.00999999978f : 0.0f;
                s->p4->x98 = s->xC;
                s->p4->x9C = s->x14;
                s->p4->fA0 = 0.5f * s->f24;
                s->p4->fA4 = s->f24;
                s->p4->fA8 = s->f18;
                f = s->p4->fA0 * s->p4->f90;
                if (f > 0.0625f) {
                    f = 0.0625f;
                }
                s->p4->fAC = f + s->f1C;
            } else {
                s->x48 = 0;
                s->f44 = s->f34 + s->f3C * R();
                s->p4->f90 = s->f2C;
                s->p4->f94 = (s->f2C != 0.0f) ? 0.00999999978f : 0.0f;
                s->p4->x98 = s->x8;
                s->p4->x9C = s->x10;
                s->p4->fA0 = 0.5f * s->f20;
                s->p4->fA4 = s->f20;
                s->p4->fA8 = s->f18;
                f = s->p4->fA0 * s->p4->f90;
                if (f > 0.0625f) {
                    f = 0.0625f;
                }
                s->p4->fAC = f + s->f1C;
            }
        }
        func_00131E30(s->p4, dt);
    }
}
