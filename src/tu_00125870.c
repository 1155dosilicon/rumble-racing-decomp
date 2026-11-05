typedef struct { int x0, x4; unsigned short x8; short pa; } T;
typedef struct { char p[8]; int x8, xc; unsigned char x10, x11; unsigned short x12; char p14[6]; short x1a; char p1c[8]; int x24; char p28[4]; T *x2c; char p30[0xa4]; unsigned char xd4; char r[3]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001EF774, D_001EF9C4, D_001EF9BC;
extern volatile signed char D_001EF9D4;
extern int D_001EF9B8;
int func_00125580(void);
void func_00126560(void);
void func_00126830(void);
void func_00124820(void);
int func_00125870(int a, int b)
{
    E *e = &D_001EF9E0[D_001EF9DC];
    T *t;
    if (e->xd4 == 4 || e->xd4 == 5) {
        if (D_001EF774 == 3) {
            return 0;
        }
        if (func_00125580() == 0) {
            return 0;
        }
        if (D_001EF774 != 2 && D_001EF774 != 0) {
            e->x10 = 1;
            func_00126560();
            func_00126830();
            D_001EF774 = 2;
        }
        D_001EF9B8 = 0x7FFFFFFF;
        D_001EF9C4 = 0x40;
        D_001EF9BC = 0;
        func_00124820();
        D_001EF9D4 = 0;
        e->xd4 = b ? 1 : 0;
        e->x1a++;
        t = &e->x2c[a];
        e->x11 = 0;
        e->x10 = 0;
        e->xc = a;
        e->x8 = e->x24 + t->x4;
        e->x12 = t->x8;
        return 1;
    }
    return 0;
}
