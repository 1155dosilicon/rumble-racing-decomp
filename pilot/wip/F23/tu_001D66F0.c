typedef struct {
    char pad[0x610];
    char c610;
    char c611;
    float f614;
    float f618;
    float f61C;
    int x620;
    int x624;
    int x628;
} S;

inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }

void func_001D66F0(S *s, float a, float b, float c, char d) {
    int k;
    s->f614 = a;
    s->f61C = c;
    s->c611 = d;
    s->x620 = 0;
    s->c610 = 1;
    k = F(b);
    if (b == (float)k) {
        s->f618 = 1.0f;
        s->x628 = k;
    } else {
        s->f618 = b - (float)k;
        s->x628 = k + 1;
    }
}
