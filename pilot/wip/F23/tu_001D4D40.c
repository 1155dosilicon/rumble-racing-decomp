typedef struct { float x, y, z, w; } V;
typedef struct {
    char pad[0x3E];
    unsigned short w;
    unsigned short h;
} Tex;
typedef struct {
    V a[12];
    V b[24];
    V c[24];
    V d[24];
    char pad0[0x5F0 - 0x540];
    float f5F0;
    char pad1[0x604 - 0x5F4];
    Tex *tex;
    char pad2[0x610 - 0x608];
    char c610;
    char pad3[0x62C - 0x611];
    float f62C;
    char pad4[0x63C - 0x630];
    float f63C;
} S;

extern float *D_001F2044;
extern void func_001D4BC0(S *, int, int, float);
extern void func_001D4D10(S *);

inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }

static void func_001D4D40(S *s) {
    V *pa = s->a;
    V *pb = s->b;
    V *pc = s->c;
    V *pd = s->d;
    int i;
    float ang = 0.0f;
    float hw = (0.7f * (0.5f * (0.001953125f * (float)(int)s->tex->w))) * s->f63C;
    float hh = (0.75f * (0.5f * (0.0022321429f * (float)(int)s->tex->h))) * s->f63C;
    for (i = 0; i < 12; i++) {
        float *tab = D_001F2044;
        int idx = F(2607.5945f * ang);
        float sn = tab[idx & 0x3FFF];
        float cs = tab[(idx + 0x1000) & 0x3FFF];
        float x = s->f63C * (sn * s->f5F0);
        float y = 1.1f * (s->f63C * (-cs * s->f5F0));
        pa->x = x;
        pa->y = y;
        pa->z = 1.0f;
        pa->w = 1.0f;
        pa++;
        if (pb) {
            pb[0].x = x - hw;
            pb[0].y = y - hh;
            pb[0].z = 1.0f;
            pb[0].w = 1.0f;
            pb[1].x = x + hw;
            pb[1].y = y + hh;
            pb[1].z = 1.0f;
            pb[1].w = 1.0f;
        }
        if (pc) {
            pc[0].x = 0.0f;
            pc[0].y = 0.0f;
            pc[0].z = 0.0f;
            pc[0].w = 1.0f;
            pc[1].x = 1.0f;
            pc[1].y = 1.0f;
            pc[1].z = 0.0f;
            pc[1].w = 1.0f;
        }
        pd->x = 0.5f;
        pd->y = 0.5f;
        pd->z = 0.5f;
        pd->w = 0.5f;
        pd++;
        pb++;
        pc++;
        pd->x = 0.5f;
        pd->y = 0.5f;
        pd->z = 0.5f;
        pd->w = 0.5f;
        pb++;
        pc++;
        pd++;
        ang += 0.5235988f;
    }
}

void func_001D4F10(S *s, float f) {
    s->f63C = f;
    s->f62C = 0.037f;
    func_001D4BC0(s, 0x550, 0x3D0, 0.037f);
    func_001D4D40(s);
    func_001D4D10(s);
    s->c610 = 0;
}
