typedef struct { char c; char b; short s; int f; int x; int y; int z; int u; int v; } C;
C *func_001ABFB0(int);
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_001AC050(int s, float *p, float u, float v)
{
    C *e = func_001ABFB0(3);
    if (e) {
        e->s = s;
        e->x = F(4096.0f * p[0]);
        e->y = F(4096.0f * p[1]);
        e->z = F(4096.0f * p[2]);
        e->u = F(65536.0f * u);
        e->v = F(65536.0f * v);
        e->f = 1;
    }
}
