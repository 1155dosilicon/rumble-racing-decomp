typedef struct { int x0, x4, x8, xc, x10; } F;
extern int D_001F0184;
extern F *D_001F0180;
int func_00126AD0(int, int, int, int);
void func_00127440(int dt)
{
    F *f = D_001F0180;
    int i;
    for (i = 0; i < D_001F0184; i++) {
        if (f->x0 != 0) {
            f->x8 -= dt;
            if (f->x8 < 0) {
                f->x8 += f->x4;
                if (func_00126AD0(f->xc, 0, -1, 0) != 0) {
                    func_00126AD0(f->x10, 0, -1, 0);
                    if (f->x0 > 0) {
                        f->x0--;
                    }
                }
            }
        }
        f++;
    }
}
