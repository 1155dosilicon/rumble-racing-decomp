typedef struct {
    int x0;
    float x;
    float y;
    float z;
    char pad[0x10];
} Elem20;

typedef struct {
    char pad0[0x40];
    float x40[0x1D];
    int xB4;
} Obj;

extern int D_001F2870;

void func_00162670(int *, float *, int);
int func_0017DA60(int, float *);

inline int F(float f)
{
    int r;
    asm {
        cvt.w.s f, f
        mfc1 r, f
    }
    return r;
}

void func_0016CA40(Obj *a0)
{
    func_00162670(&a0->xB4, a0->x40, 0);
    if (a0->xB4 == 0) {
        float tmp[3];
        int idx = func_0017DA60(D_001F2870, a0->x40);
        Elem20 *p = (Elem20 *)((idx << 5) + D_001F2870);
        tmp[0] = (float)(F(p->x) << 8);
        tmp[1] = (float)(F(p->y) << 8);
        tmp[2] = (float)(F(p->z) << 8);
        func_00162670(&a0->xB4, tmp, 0);
    }
}
