typedef struct { char c; char b; short s; int p; int q; int x; int y; int z; } C;
typedef struct { char pad[0x40]; float x, y, z; } V;
extern int D_001F3618, D_001F3614;
extern V *D_001F3610;
C *func_001ABFB0(int);
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_001AC910(unsigned char t)
{
    C *e = func_001ABFB0(t);
    if (e) {
        e->p = D_001F3618;
        e->q = D_001F3614;
        if (D_001F3610) {
            e->x = F(4096.0f * D_001F3610->x);
            e->y = F(4096.0f * D_001F3610->y);
            e->z = F(4096.0f * D_001F3610->z);
        } else {
            e->x = 0;
            e->y = 0;
            e->z = 0;
        }
    }
}
