typedef struct { char p0[3]; unsigned char x3; int x4; char p8[0x10]; unsigned char x18[3]; unsigned char x1b; int x1c; int x20; char p24[6]; unsigned char x2a; char q; } P;
extern P D_001EF390[8];
extern int D_001EF388;
void func_00123290(int i, int v)
{
    P *p = &D_001EF390[i];
    if (p->x4 != 0 && p->x2a != 0) {
        int k = p->x1b;
        if (k != 0xFF) {
            v = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);

            if (v != 0) {
                p->x18[k] = v;
                p->x20 = D_001EF388 + 0x4B;
            } else {
                p->x18[k] = 0;
                p->x20 = 0;
            }
            p->x3 = 1;
        }
    }
}
