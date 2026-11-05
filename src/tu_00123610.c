typedef struct { int x0, x4, x8, xc; unsigned char x10, x11; char p12[2]; short x14; unsigned short x16; char p18[4]; int x1c, x20, x24; char p28[4]; int x2c; char p30[0x64]; char x94[0x44]; } E;
extern E D_001EF9E0[2];
extern int D_001EF9DC;
int func_00122270(int);
int func_001221A0(char *);
int func_00122290(int);
void func_00127BA0(int);
void func_00123610(void)
{
    E *e = &D_001EF9E0[D_001EF9DC];
    func_00122270(e->x0);
    e->x16 = 0xFFFF;
    e->x14 = 0;
    e->x1c = 0;
    e->x20 = 0;
    e->x24 = 0;
    e->x11 = 1;
    e->x0 = func_001221A0(e->x94);
    if (e->x2c != 0) {
        func_00127BA0(((int *)e->x2c)[-1]);
        e->x2c = 0;
    }
    e->x4 = func_00122290(e->x0);
    e->x8 = 0;
    e->x10 = 0;
}
