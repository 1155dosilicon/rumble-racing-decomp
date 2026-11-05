typedef struct { char p[0xc]; int xc, x10; short x14, x16, x18, x1a; } S;
typedef struct { int x0; S *x4; } A;
extern int *D_001F0188;
void func_00127770(A *, int);
void func_001279B0(int dt)
{
    int *p = D_001F0188;
    int n, m;
    A **q = (A **)(p + 1);
    A *a;
    S *s;
    for (n = p[0]; n > 0; n--) {
        a = *q++;
        s = a->x4;
        for (m = (s->x16 >> 8) & 0xF; m > 0; m--) {
            func_00127770(a, 1);
        }
        for (m = (s->x16 >> 12) & 0xF; m > 0; m--) {
            func_00127770(a, 0);
        }
        s->x16 &= 0xFF;
        if (s->x1a < s->x14 && s->x18 != 0 && !(s->x16 & 1)) {
            s->x10 = (short)(s->x10 - dt);
            if (s->x10 < 0) {
                s->x10 += s->xc;
                func_00127770(a, 1);
            }
        }
    }
}
