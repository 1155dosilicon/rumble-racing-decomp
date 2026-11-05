typedef struct {
    char pad[0x614];
    float f614;
    float f618;
    float f61C;
    float f620;
    int x624;
    int x628;
} S;

extern void func_001D4580(S *, int);
extern void func_001D4590(S *, int, float);

inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }

void func_001D7540(S *s, float f) {
    int k;
    float a, b;
    if (f == (float)F(f)) {
        func_001D4580(s, F(f));
    } else {
        a = s->f614;
        b = (s->f620 - s->f61C) + a * (1.0f - s->f618);
        b -= f * a;
        k = 0;
        if (b < 0.0f) {
            float t = -b;
            k = F(t / a);
            b = a - (t - (float)k * a);
            k++;
        }
        func_001D4590(s, s->x628 + k, 1.0f - b / s->f614);
    }
}
