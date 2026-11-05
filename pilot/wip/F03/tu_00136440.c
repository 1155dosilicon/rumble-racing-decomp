typedef struct {
    unsigned char flags;
    char pad0[3];
    float f4;
    int x8, xC, x10;
    float f14;
    float f18;
    int x1C;
    float f20[5];
    float f34[16];
} Sub8;

typedef struct {
    float a, b, c;
} Poly;

typedef struct {
    unsigned int x0;
    float f4;
    Sub8 *p8;
    Poly poly[16];
    float fCC;
    float fD0;
    float fD4;
    float fD8;
    char cDC;
    char pad0[3];
    float fE0;
    float fE4[5];
    float fF8;
    float fFC;
    float f100;
    float f104;
    float f108;
    float f10C;
    float f110;
    float f114;
    float f118;
} B;

typedef struct {
    Sub8 *p0;
    float f4;
    float f8;
} C;

inline int F(float f)
{
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

inline int F2(float f)
{
    int r = F(4096.0f * f);
    r = (r & 1) ? (r >> 12) + 1 : (r >> 12);
    return r;
}

void func_00136440(void *a0, B *b, C *c)
{
    int i;
    int n;

    b->p8 = c->p0;
    b->x0 = b->p8->flags & ~0x80;
    b->f4 = c->f8;
    b->fD4 = 1.0f;
    if ((b->p8->flags & 0x80) == 0) {
        b->p8->f18 = (0.05700357258f * b->p8->f18) / 100.0f;
        b->p8->f14 = 100.0f / (0.05700357258f * b->p8->f14);
        for (i = 0; i < 5; i++) {
            b->p8->f20[i] = 0.0007999999798f * (93.86660004f * b->p8->f20[i]);
        }
        b->p8->flags |= 0x80;
    }
    n = F2(b->p8->f4 / 1000.0f);
    for (i = 0; i < n - 1; i++) {
        float x0 = 1000.0f * (float)i;
        float x1 = 1000.0f * (float)(i + 1);
        float x2 = 1000.0f * (float)(i + 2);
        float y0 = 0.05700357258f * b->p8->f34[i];
        float y1 = 0.05700357258f * b->p8->f34[i + 1];
        float y2 = 0.05700357258f * b->p8->f34[i + 2];
        float k = (x2 * x2 - x0 * x0) / (x1 * x1 - x0 * x0);
        b->poly[i].b = ((y2 - y0) - k * (y1 - y0)) / ((x2 - x0) - k * (x1 - x0));
        b->poly[i].a = ((y1 - y0) - b->poly[i].b * (x1 - x0)) / (x1 * x1 - x0 * x0);
        b->poly[i].c = y0 - x0 * (b->poly[i].a * x0) - b->poly[i].b * x0;
    }
    b->poly[i].a = b->poly[i - 1].a;
    b->poly[i].b = b->poly[i - 1].b;
    b->poly[i].c = b->poly[i - 1].c;
    b->poly[i + 1].a = b->poly[i].a;
    b->poly[i + 1].b = b->poly[i].b;
    b->poly[i + 1].c = b->poly[i].c;
    b->fFC = 0.0f;
    b->cDC = -1;
    b->f108 = 0.0f;
    b->fD8 = 0.0f;
    b->fD0 = 0.0f;
    b->fCC = 0.0f;
    b->f100 = 0.0f;
    b->f104 = 0.0f;
    b->f10C = 0.0f;
    b->f110 = 2.0f * b->poly[0].c;
    b->f114 = 0.0f;
    b->f118 = 0.0f;
    for (i = 0; i < 5; i++) {
        b->fE4[i] = ((0.1046665981f * b->p8->f4) * (0.9350000024f * c->f4)) / b->p8->f20[i];
        if (i == 0) {
            b->fE4[i] = -b->fE4[i];
        }
    }
    b->fF8 = 15.76958847f;
}
