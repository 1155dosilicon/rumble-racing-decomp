typedef struct {
    int *p;
    int n;
} S_1F4A20;

extern char D_00000D90[];
extern float *D_001F2044;
extern int D_001F4A10[4];
extern S_1F4A20 D_001F4A20[13];
extern int D_001F4A88;

extern int *func_00120E60(int, int, int);

inline int F(float f) {
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

inline float my_sin(float x) {
    return D_001F2044[F(2607.5945f * x) & 0x3FFF];
}

inline float my_cos(float x) {
    return D_001F2044[F(4096.0f + 2607.5945f * x) & 0x3FFF];
}

static int *func_001B7610(int *p, float *q, int x) {
    int *qi = (int *)q;
    p[0] = qi[0];
    p[1] = qi[1];
    p[2] = qi[2];
    p[3] = x;
    return p + 4;
}

static int *func_001B7640(int idx, int count) {
    int *p;
    D_001F4A88++;
    p = func_00120E60((count + 2) << 4, 2, 0x10);
    D_001F4A20[idx].p = p;
    D_001F4A20[idx].n = count + 2;
    p[0] = ((count + 1) << 16) | 0x6C00C006;
    p[1] = count | 0x8000;
    p[2] = 0x20264000;
    p[3] = 0x41;
    p[4] = 0;
    return p + 5;
}

static void func_001B76F0(int *p) {
    p[0] = 0x17000000;
    p[1] = 0;
    p[2] = 0;
}

void func_001B7710(int idx, int n) {
    float v[3];
    int *p;
    int i;
    int flag;

    p = func_001B7640(idx, (n + 1) * 2);
    flag = 2;
    for (i = 0; i <= n; i++) {
        float ang = (6.2831855f / (float)n) * (float)i;
        v[0] = my_cos(ang);
        v[1] = my_sin(ang);
        v[2] = 0.0f;
        p = func_001B7610(p, v, flag | 1);
        p = func_001B7610(p, v, flag);
        flag = 0;
    }
    func_001B76F0(p);
}

void func_001B7810(int idx, int n) {
    float v[3];
    int *p;
    int i, j, done, flag;

    p = func_001B7640(idx, n * 14);
    for (i = 0; i < n; i++) {
        float step = (3.1415927f / (float)n) * (float)i;
        float base;
        flag = 2;
        base = 1.5707964f + step;
        for (j = 0; j <= 4; j++) {
            float ang = base + 1.5707964f * (float)j;
            float r;
            if (j & 1) {
                r = 0.03125f;
            } else {
                r = 1.0f;
            }
            v[0] = my_cos(ang) * r;
            v[1] = my_sin(ang) * r;
            v[2] = 0.0f;
            p = func_001B7610(p, v, flag | 1);
            p = func_001B7610(p, v, flag);
            flag = 0;
        }
        flag = 2;
        j = 0;
        done = 0;
        do {
            float ang, r;
            if (j == 2) {
                j++;
            } else if (j == 4) {
                done = 1;
                j = 2;
            }
            ang = base + 1.5707964f * (float)j;
            if (j & 1) {
                r = 0.03125f;
            } else {
                r = 1.0f;
            }
            v[0] = my_cos(ang) * r;
            v[1] = my_sin(ang) * r;
            v[2] = 0.0f;
            p = func_001B7610(p, v, flag | 1);
            if (j == 1) {
                flag = 0;
            }
            j++;
        } while (!done);
    }
    func_001B76F0(p);
}

void func_001B7A90(void) {
    D_001F4A10[0] = (((unsigned int)D_00000D90) >> 3) | 0x14000000;
    D_001F4A10[1] = 0;
    D_001F4A10[2] = 0;
    D_001F4A10[3] = 0;
    func_001B7710(8, 3);
    func_001B7710(9, 4);
    func_001B7710(10, 5);
    func_001B7710(11, 6);
    func_001B7710(12, 8);
    func_001B7710(0, 10);
    func_001B7710(1, 16);
    func_001B7710(2, 24);
    func_001B7710(3, 32);
    func_001B7810(4, 1);
    func_001B7810(5, 2);
    func_001B7810(6, 3);
    func_001B7810(7, 4);
}
