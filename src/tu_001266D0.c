extern unsigned char D_001EF64D;
extern int D_001EF764;
extern int D_001EF660[64];
int func_001266D0(void)
{
    int *s;
    int a;
    if (D_001EF64D == 1) {
        return 0;
    }
    s = &D_001EF660[D_001EF764];
    a = *s;
    if (a != 0) {
        *s = 0;
        if (++D_001EF764 >= 0x40) {
            D_001EF764 = 0;
        }
    }
    return a;
}
