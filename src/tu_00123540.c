typedef struct { int x0, x4, x8, xc; unsigned char x10, x11; char p12[2]; short x14; char p16[0xe]; int x24; char p28[0x6c]; char x94[0x44]; } E;
extern E D_001EF9E0[2];
extern int D_001EF9DC;
extern unsigned char D_001EF64E;
void func_0011AF44(char *, char *);
int func_0011B058(char *);
int func_00122270(int);
int func_001221A0(char *);
int func_00122290(int);
void func_00123540(void)
{
    char buf[0x40];
    E *e = &D_001EF9E0[D_001EF9DC];
    int n;
    func_0011AF44(buf, e->x94);
    n = func_0011B058(buf);
    buf[n - 5] = 0x2E;
    buf[n - 4] = 0x41;
    buf[n - 3] = 0x56;
    if (D_001EF64E != 0) {
        buf[n - 2] = 0x32;
        buf[n - 1] = 0;
    } else {
        buf[n - 2] = 0;
    }
    func_00122270(e->x0);
    e->x24 = 0;
    e->x14 = 0;
    e->x11 = 1;
    e->x0 = func_001221A0(buf);
    e->x4 = func_00122290(e->x0);
    e->x8 = 0;
    e->x10 = 1;
}
