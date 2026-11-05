typedef struct {
    float x, y, z, w;
} V __attribute__((aligned(16)));

extern void *D_001F4B50;
extern float *D_001F2044;

void func_001BFE50(void *);
void func_001BFE60(void *);

inline int F(float f)
{
    int r;
    asm { cvt.w.s f8, f; mfc1 r, f8; }
    return r;
}

inline void vmul(V *r, V *a, float f)
{
    asm { .set noreorder; lqc2 vf9, 0(a); mfc1 t0, f; qmtc2.ni t0, vf11; vmulx.xyzw vf12, vf9, vf11x; sqc2 vf12, 0(r); .set reorder }
}

void func_001C03E0(void)
{
    if (D_001F4B50 != 0) {
        func_001BFE50(D_001F4B50);
    }
}

void func_001C0410(void)
{
    if (D_001F4B50 != 0) {
        func_001BFE60(D_001F4B50);
    }
}

void func_001C0440(V *out, float a, float b, float scale)
{
    int idx;
    float s1, c1, s2, c2;
    float *tab;

    if (b == 0.0f) {
        out->y = 1.0f;
        out->z = 0.0f;
        out->x = 0.0f;
    } else {
        tab = D_001F2044;
        idx = F(2607.5945f * b);
        s1 = tab[idx & 0x3FFF];
        c1 = tab[(idx + 0x1000) & 0x3FFF];
        if (a == 0.0f) {
            out->x = 0.0f;
            out->y = c1;
            out->z = s1;
        } else {
            idx = F(2607.5945f * a);
            s2 = tab[idx & 0x3FFF];
            c2 = tab[(idx + 0x1000) & 0x3FFF];
            out->y = c1;
            out->x = s1 * s2;
            out->z = s1 * c2;
        }
    }
    out->w = 0.0f;
    vmul(out, out, scale);
    out->w = 1.0f;
}
