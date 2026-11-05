typedef struct {
    char *x0;
    char pad[0x1180];
    float f1184[3];
    float f1190;
} Item;

typedef struct {
    void *x0;
    Item *cur;
} Mgr;

extern Mgr *D_001EB0A8;
extern unsigned int D_001F4B1C;
extern float D_001F08CC;

void func_0016B790(char *a0)
{
    Item *a1;
    float f2 = 1.0f;
    float f3;
    int i;

    D_001EB0A8->cur->x0 = a0;
    a1 = D_001EB0A8->cur;
    f3 = *(float *)(a1->x0 + 0x468) * 0.015f;
    if (D_001F4B1C >= 0x4C) {
        unsigned int n = D_001F4B1C;
        if (n >= 0x65) {
            n = 0x64;
        }
        f2 = 1.0f - (float)(n - 0x4B) * 0.024f;
    }
    if (D_001F08CC > 0.0f) {
        float f4 = D_001F08CC;
        float f0;
        if (f4 > 1.0f) {
            f4 = 1.0f;
        }
        f0 = 1.0f - f4 * 0.6f;
        if (f0 < f2) {
            f2 = f0;
        }
    }
    f3 *= f2;
    a1->f1184[0] = f3;
    a1->f1190 = 1.0f / f3;
    for (i = 1; i < 3; i++) {
        a1->f1184[i] = a1->f1184[i - 1] * 2.0f;
    }
}
