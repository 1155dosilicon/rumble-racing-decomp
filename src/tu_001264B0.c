typedef struct { char p[0x14]; unsigned short x14, x16; } A;
typedef struct { char p[0x28]; int x28; char q[0xac]; } E;
extern unsigned char D_001EF64C;
extern int D_001EF884, D_001EF76C, D_001EF9DC;
extern A *D_001EF780[64];
extern E D_001EF9E0[2];
A *func_001264B0(void)
{
    A **s;
    A *a;
    if (D_001EF64C == 1) {
        return 0;
    }
    s = &D_001EF780[D_001EF884];
    a = *s;
    if (a != 0) {
        D_001EF76C = a->x16 + 1;
        if (D_001EF76C >= a->x14) {
            D_001EF76C = D_001EF9E0[D_001EF9DC].x28;
        }
        *s = 0;
        if (++D_001EF884 >= 0x40) {
            D_001EF884 = 0;
        }
    }
    return a;
}
