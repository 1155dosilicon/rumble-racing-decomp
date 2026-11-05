typedef struct {
    int v[4];
} V __attribute__((aligned(16)));

typedef struct {
    float a;
    float b;
    float c;
} T;

typedef struct {
    char pad[0xD8];
    char *p[8];
} G;

extern char *D_001F1AA0;
extern float D_001F4BA0;
extern T D_001F4BD0[4];
extern G *D_001F28FC;
extern float D_001ED9C0[4];

void func_00154750(char *);
float func_00162670(char *, float *, char *);

inline void qcpy(V *d, V *s)
{
    asm {
        .set noreorder
        lq t0, 0(s)
        sq t0, 0(d)
        .set reorder
    }
}

void func_001C5120(char *a, V *b, int c)
{
    if (a == 0) {
        a = D_001F1AA0;
    }
    qcpy((V *)(a + 0x2F0), b);
    if (c != 0) {
        func_00154750(a);
    }
}

void func_001C5160(int i)
{
    char *p;
    D_001F4BD0[i].a = D_001F4BA0;
    D_001F4BD0[i].b = 1.5625f;
    D_001F4BD0[i].c = 0.75f;
    p = D_001F28FC->p[i];
    *(float *)(D_001F28FC->p[i] + 0x5D0) = func_00162670(p + 0x5BC, D_001ED9C0, p + 0x5C0);
}
