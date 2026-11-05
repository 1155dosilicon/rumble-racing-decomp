typedef struct { float x, y, z, w; } V;
extern int D_001F21D8;
extern V D_001F20E0;
inline void vcopy(V *d, V *s) { asm { lq t0, 0(s); sq t0, 0(d) } }
inline void vzero(V *d) { asm { sq zero, 0(d) } }
void func_00126A90(char *a)
{
    if (D_001F21D8 != 0) {
        if (a != 0) {
            a += 0x40; vcopy(&D_001F20E0, (V *)a);

            D_001F20E0.w = 1.0f;
        } else {
            vzero(&D_001F20E0);
        }
    }
}
