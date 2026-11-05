typedef struct { short x0, x2, x4; short p6; int x8; } S;
typedef struct { char p[0x34]; int x34; } G;
extern S D_001EFDC0[0x4D];
extern G *D_001F21C0;
extern int D_001F2270, D_001F22B8;
extern unsigned char D_001E7990[][4];
extern float D_001E7AD0[];
unsigned int func_00127ED0(void);
inline int F(float f) { int r; asm { cvt.w.s f0, f; mfc1 r, f0; } return r; }
int func_00125B50(int idx, int arg)
{
    S *s;
    int n, r;
    unsigned char k;

    if (D_001F21C0->x34 < 0) {
        return -1;
    }
    if (D_001F2270 == 1) {
        return -1;
    }
    k = idx;
    s = &D_001EFDC0[k];
    n = s->x2;
    if (n <= 0) {
        return -1;
    }
    if (D_001E7990[k][D_001F21C0->x34] < func_00127ED0() % 100) {
        return -1;
    }
    if (D_001F22B8 - s->x8 < arg * 1200 + F(1200.0f * D_001E7AD0[D_001F21C0->x34])) {
        return -1;
    }
    s->x8 = D_001F22B8;
    if (n == 1) {
        r = 0;
    } else {
        r = (int)(func_00127ED0() >> 1) % n;
        if (r == s->x4) {
            r++;
            if (r == n) {
                r = 0;
            }
        }
    }
    s->x4 = r;
    return s->x0 + r;
}
