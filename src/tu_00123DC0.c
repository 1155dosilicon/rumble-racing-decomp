typedef struct { char p[0x14]; unsigned short x14, x16, x18; short x1a; char q[0xbc]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001F21BE, D_001F2170;
int func_00123DC0(void)
{
    E *e = &D_001EF9E0[D_001EF9DC];
    int v = e->x16;
    int a;
    int t;
    if (v != 0xFFFF && v != 0) {
        if (D_001F21BE != 0) {
            return (e->x14 << 10) / v;
        }
        a = e->x1a;
        if (a == -2) {
            return 0x400;
        }
        if (a == -1) {
            return (e->x14 << 9) / v + 0x200;
        }
        if (a == 0) {
            return (e->x14 << 8) / v;
        }
        t = D_001F2170;
        if (a > t) {
            a = t;
        }
        return (a << 8) / t + 0x100;
    }
    return e->x18;
}
