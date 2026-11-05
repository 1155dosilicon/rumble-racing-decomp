typedef struct { float x, y, z, w; } V __attribute__((aligned(16)));
typedef struct {
    char pad0[0x50];
    V c50;
    V c60;
    char pad1[0x78 - 0x70];
    float f78;
    float f7C;
    int x80;
    int x84;
} Sub;

typedef struct {
    V a[60];
    V b[12][2];
    Sub sub;
    char pad2[0x5F4 - 0x5D0];
    float f5F4;
    float f5F8;
    int pad3[3];
    int x608;
} S;

typedef struct {
    int pad[6];
    float f18;
    float f1C;
} A1;

extern void func_001D63E0(A1 *, Sub *);
inline void qcpy(int *d, int *s) { asm { .set noreorder; lq t0, 0(s); sq t0, 0(d); .set reorder } }

void func_001D4A60(S *s, A1 *a1, int idx) {
    Sub *sub = &s->sub;
    s->sub.f78 = (s->f5F4 + s->a[idx].x) - a1->f18;
    s->sub.f7C = (s->f5F8 + s->a[idx].y) - a1->f1C;
    qcpy((int *)&sub->c50, (int *)&s->b[idx][0]);
    sub->c50.w = 0.2f;
    qcpy((int *)&sub->c60, (int *)&sub->c50);
    sub->c60.w = 0.0f;
    sub->x84 = s->x608;
    func_001D63E0(a1, sub);
}
