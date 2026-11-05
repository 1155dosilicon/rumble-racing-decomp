typedef struct { int x0, x4; unsigned short x8; short pa; } T;
typedef struct { char p0[0x34]; short x34; char x36; char p; int x38, x3c; } Q;
typedef struct { char p[8]; int x8, xc; unsigned char x10, x11; unsigned short x12; char p14[0x10]; int x24; char p28[4]; T *x2c; short x30, x32; char p34[0xa4]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001F21E4, D_001F21BE, D_001EF9C4, D_001EF774, D_001EF9BC;
extern volatile signed char D_001EF9D4;
extern int D_001F22B8, D_001F22C0, D_001EF648, D_001EF9C0, D_001EF9B8;
void func_001259C0(void);
void func_001AC8D0(int, int);
void func_001AC9C0(int, int);
unsigned char func_00125580(void);
void func_00126560(void);
void func_00126830(void);
void func_00124820(void);
int func_00125150(int *);
void func_00125620(void)
{
    E *e;
    Q *q;
    T *t;
    int id, off;
    if (D_001F21E4 == 4) {
        if (D_001F21BE != 0) {
            if (D_001F22B8 >= 0x12C) { } else { return; }
        }
        if (D_001EF648 != 0 && D_001EF648 < D_001F22B8) {
            func_001259C0();
        } else {
            e = &D_001EF9E0[D_001EF9DC];
            if (e->x30 > 0 && !(D_001EF9C4 & 0x70)) {
                off = e->x32 * 12;
                q = (Q *)(off + (int)e);
                id = q->x34;
                if (q->x36 != 0) {
                    func_001AC8D0(id, q->x38);
                } else {
                    func_001AC8D0(-1, 0);
                }
                off = e->x32 * 12;
                func_001AC9C0(id, ((Q *)(off + (int)e))->x3c);
                if (id == D_001EF9C0) {
                    D_001EF9C4 &= 0xF7;
                } else {
                    if (D_001EF774 == 3) {
                        return;
                    }
                    if (func_00125580() != 1) {
                        return;
                    }
                    if (D_001EF774 != 2 && D_001EF774 != 0) {
                        e->x10 = 1;
                        func_00126560();
                        func_00126830();
                        D_001EF774 = 2;
                    }
                    D_001EF9C4 = 0x40;
                    D_001EF9C0 = id;
                    D_001EF9BC = 0;
                    D_001EF9B8 = D_001F22C0 + 0x20D0;
                    func_00124820();
                }
                e->x32 = (e->x32 + 1) & 7;
                e->x30--;
                D_001EF9D4 = 0;
                if (D_001EF9C4 != 0x40) {
                    func_00125150(0);
                } else {
                    t = &e->x2c[id];
                    e->x11 = 0;
                    e->x10 = 0;
                    e->xc = id;
                    e->x8 = e->x24 + t->x4;
                    e->x12 = t->x8;
                }
            }
        }
    }
}
