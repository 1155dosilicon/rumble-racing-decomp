typedef struct { char p0[3]; unsigned char x3; int x4; char p8[0x10]; unsigned char x18[2]; unsigned char x1a; char p1b; int x1c; char p20[0xa]; unsigned char x2a; char q; } P;
extern P D_001EF390[8];
extern int D_001EF388;
void func_00123200(int i, int on)
{
    P *p = &D_001EF390[i];
    if (p->x4 != 0 && p->x2a != 0) {
        int k = p->x1a;
        if (k != 0xFF) {
            if (on != 0) {
                p->x18[k] = 1;
                p->x1c = D_001EF388 + 0x4B;
            } else {
                p->x18[k] = 0;
                p->x1c = 0;
            }
            p->x3 = 1;
        }
    }
}
