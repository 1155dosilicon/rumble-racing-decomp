typedef struct {
    int x0, x4, x8, xc;
    float x10;
    int x14, x18;
    float x1c, x20, x24, x28, x2c, x30, x34, x38, x3c, x40, x44, x48, x4c, x50;
    int pad0[3];
    int v60[4];
    int x70, x74, x78, x7c, x80;
    char pad1[0x110 - 0x84];
} S;

typedef struct {
    char pad0[0x60];
    int v60[4];
    char pad1[0xD0 - 0x70];
    int vD0[4];
    char pad2[0x154 - 0xE0];
    float f154;
} SubC;

typedef struct {
    int x0, x4, x8, xc;
} Sub10;

typedef struct {
    int x0, x4, x8;
    SubC *sc;
    Sub10 *s10;
    int x14, x18;
    unsigned int x1c;
} A;

extern unsigned char D_001F21BF;

void *func_00134230(S *);
void func_00131150(void *, int, int *, int *, int);

inline void qcpy(int *d, int *s)
{
    asm {
        .set noreorder
        lq t0, 0x0(s)
        sq t0, 0x0(d)
        .set reorder
    }
}

void func_00136080(A *a)
{
    S s;
    int v[4];
    void *r;

    s.x38 = 0.785398185f;
    s.x3c = 3.14159274f;
    s.x28 = 0.25f * a->sc->f154;
    s.x2c = 0.5f * a->sc->f154;
    s.x30 = 0.0f;
    s.x34 = 0.03125f;
    s.x1c = 0.0f;
    s.x20 = 0.0f;
    s.x24 = 0.0f;
    s.x40 = 0.0f;
    s.x44 = 0.0f;
    s.x48 = 0.0f;
    s.x4c = 0.0f;
    s.x70 = 0;
    s.x74 = 0;
    s.x78 = 0;
    s.xc = 100;
    s.x8 = 0x200000;
    s.x7c = (a->x1c & 0x1000000) ? a->s10->xc : 0;
    s.x10 = 0.0f;
    s.x14 = 0;
    s.x18 = 0;
    s.x80 = 0;
    s.x0 = 0;
    s.x4 = 0;
    s.x50 = 0.625f;
    qcpy(s.v60, a->sc->vD0);
    qcpy(v, a->sc->v60);
    v[1] = 0;
    r = func_00134230(&s);
    if (r != 0) {
        func_00131150(r, 0x35, a->sc->vD0, v, D_001F21BF ? 10 : 50);
    }
}
