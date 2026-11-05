typedef struct { char p[8]; int x8, xc; unsigned char x10; char p11[0xb]; int x1c, x20, x24; char q[0xb0]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001EF9C4, D_001EF774;
extern int D_001EF770, D_001EF76C;
int func_001AC550(void);
int func_001AC560(void);
unsigned char func_00126660(void);
void func_001AC6B0(int);
void func_001262C0(int a)
{
    E *e;
    int n;
    if (a != 0) {
        n = func_001AC550();
    } else {
        n = 1;
    }
    e = &D_001EF9E0[D_001EF9DC];
    if (e->x1c != 0 && n > 0 && e->x10 != 0) {
        if (!(D_001EF9C4 & 0x40)) {
            if (D_001EF774 == 0) {
                D_001EF770 = 0;
                D_001EF774 = 3;
            } else {
                D_001EF774 = 4;
            }
            e->x8 = e->x24 + e->x20 + D_001EF76C * 0x6000;
            e->xc = -1;
            e->x10 = 0;
        }
    } else {
        if (func_001AC560() == 0 && func_00126660() == 1) {
            func_001AC6B0(0);
        }
    }
}
