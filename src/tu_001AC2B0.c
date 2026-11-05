typedef struct { char c; char b; short s; int x; int y; int z; } C;
extern int D_001F31BC;
C *func_001ABFB0(int);
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_001AC2B0(float *p, int b)
{
    C *e;
    if (D_001F31BC) {
        e = func_001ABFB0(0x1B);
        if (e) {
            e->x = F(4096.0f * p[0]);
            e->y = F(4096.0f * p[1]);
            e->z = F(4096.0f * p[2]);
            e->b = b;
        }
    }
}
