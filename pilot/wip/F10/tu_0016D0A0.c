typedef struct SubA8 {
    int x0;
    void (*fn4)(struct SubA8 *);
    int (*fn8)(struct SubA8 *, float);
} SubA8;

typedef struct {
    float x0;
    float x4;
    float x8;
    float xC;
    char x10[0x70];
    int x80;
    char pad1[0x24];
    SubA8 *xA8;
    char pad2[0x1A];
    unsigned char xC6;
    char pad3[0xD];
    unsigned int xD4;
} Obj;

void func_0016CB10(Obj *, void *);
void func_0016BA20(void *, int);
int func_0016CDC0(Obj *, int, int);
void func_00168320(void *);
int func_0016CE10(unsigned char, Obj *, void *, int);
int func_0016CF00(Obj *, void *);
float func_001641D0(float);

inline int F(float f)
{
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

inline float my_atan2(float x, float z)
{
    if (x == 0.0f) {
        if (z < 0.0f) {
            return -1.5707964f;
        }
        return 1.5707964f;
    }
    if (x < 0.0f) {
        if (z < 0.0f) {
            return func_001641D0(z / x) - 3.1415927f;
        }
        return 3.1415927f + func_001641D0(z / x);
    }
    return func_001641D0(z / x);
}

/* @rodata 0x001E8430 */
int func_0016D0A0(unsigned char a0, Obj *a1, void *a2, int a3)
{
    switch (a0) {
    case 1:
        return 0xF0;
    case 2:
        func_0016CB10(a1, a2);
        return 0;
    case 3:
        if (a1->x80 != 0) {
            func_0016BA20(a1->x10, -1);
        }
        return 0;
    case 4:
        return func_0016CDC0(a1, 1, 1);
    case 5:
        func_00168320(a1->x10);
        if (a1->xA8 != 0) {
            a1->xA8->fn4(a1->xA8);
            a1->xA8 = 0;
        }
        return 0;
    case 6:
        if (a1->xA8 != 0) {
            if (a1->xA8->fn8(a1->xA8, (float)(int)a2 / 1200.0f) != 0) {
                a1->xA8->fn4(a1->xA8);
                a1->xA8 = 0;
            }
        }
        return 0;
    case 7:
        if (!(a1->xD4 & 0x400) || ((Obj *)a2)->xC6 == 1) {
            return 1;
        }
        return 0;
    case 8:
    case 10:
        return func_0016CE10(a0, a1, a2, a3);
    case 9:
        return func_0016CF00(a1, a2);
    case 11:
        return F(my_atan2(a1->x0, a1->x8));
    default:
        return -1;
    }
}
