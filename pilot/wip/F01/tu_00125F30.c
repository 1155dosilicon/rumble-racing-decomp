typedef struct { int x0, x4, x8, xc; unsigned char x10, x11; short x12; short x14; unsigned short x16; short x18, x1a; int x1c, x20, x24, x28, x2c; short x30, x32; char p34[0x60]; char x94[0x40]; unsigned char xd4; char r[3]; } E;
extern int D_001EF9D8, D_001EF9DC;
extern E D_001EF9E0[2];
extern volatile signed char D_001EF9D5, D_001EFBB5;
extern int D_001EFBAC, D_001EFBA8;
extern int D_001EFCC0[32];
extern char D_001E7AE0[];
void func_0011AF44(char *, char *);
int func_001221A0(char *);
int func_00122290(int);
int func_00125F30(char *name, int c)
{
    E *e;
    int i, r;
    if (D_001EFCC0[D_001EFBB5] != 0) {
        return -0x69;
    }
    r = -0x68;
    if (D_001EF9D5 != 0) {
        return r;
    }
    r = -0x67;
    if (D_001EFBAC != 0) {
        return r;
    }
    r = -0x66;
    if (D_001EFBA8 != 0) {
        return r;
    }
    i = D_001EF9D8;
    if (i <= 0) {
        i = 0;
    } else if (i >= 2) {
        return -0x65;
    }
    e = &D_001EF9E0[i];
    e->x12 = -1;
    e->x2c = 0;
    e->x8 = 0;
    e->x10 = 0;
    e->x11 = 1;
    e->x14 = 0;
    e->x16 = 0xFFFF;
    e->x18 = 0;
    e->x1a = 0;
    e->x1c = 0;
    e->x20 = 0;
    e->x24 = 0;
    e->x28 = 0;
    e->xc = -2;
    e->x30 = 0;
    e->x32 = 0;
    e->xd4 = 0;
    func_0011AF44(e->x94, name);
    if (c != 0) {
        name = D_001E7AE0;
    }
    e->x0 = func_001221A0(name);
    if (e->x0 < 0) {
        return e->x0;
    }
    e->x4 = func_00122290(e->x0);
    D_001EF9DC = i;
    D_001EF9D8++;
    return i;
}
