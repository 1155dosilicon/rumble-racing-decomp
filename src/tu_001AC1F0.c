typedef struct { char c; char b; short s; int x; int y; int z; int w; } C;
extern int D_001F31BC;
C *func_001ABFB0(int);
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_001AC1F0(int s, float *p, float w)
{
    C *e;
    if (D_001F31BC) {
        e = func_001ABFB0(0x1A);
        if (e) {
            e->s = s;
            e->x = F(4096.0f * p[0]);
            e->y = F(4096.0f * p[1]);
            e->z = F(4096.0f * p[2]);
            e->w = F(4096.0f * w) >> 8;
        }
    }
}
