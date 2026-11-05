typedef struct { float x, y, z, w; } V __attribute__((aligned(16)));

typedef struct {
    char pad0[0x50];
    V c50;
    V c60;
    float f70;
    int x74;
    float f78;
    float f7C;
    float f80;
    unsigned char *p84;
    int pad1[2];
} Sub;

typedef struct {
    V v0;
    Sub sub;
    V cA0;
    float fB0;
    float fB4;
} A1;

typedef struct {
    int pad[6];
    float f18;
    float f1C;
    float f20;
} A0;

extern void func_001D6F30(Sub *, V *, float, float, float);

inline void vmadd(V *r, V *a, V *b, float f) {
    asm {
        .set noreorder
        lqc2 vf9, 0(a)
        lqc2 vf10, 0(b)
        mfc1 t0, f
        qmtc2.ni t0, vf11
        vaddax.xyzw ACC, vf9, vf0x
        vmaddx.xyzw vf12, vf10, vf11x
        sqc2 vf12, 0(r)
        .set reorder
    }
}

int func_001D5780(A0 *a0, A1 *a1, float dt) {
    Sub *sub = &a1->sub;
    V col;
    float sc;
    a1->fB4 += dt;
    if (a1->fB4 > sub->f80) {
        return 1;
    }
    sc = (sub->f70 + a1->fB4 * a1->fB0) * a0->f20;
    vmadd(&col, &sub->c50, &a1->cA0, a1->fB4);
    if (sub->p84 && *sub->p84) {
        func_001D6F30(sub, &col, sub->f78 + a0->f18, sub->f7C + a0->f1C, sc);
    }
    return 0;
}
