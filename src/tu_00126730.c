extern unsigned char D_001EF768, D_001EF64D;
extern int D_001EF764;
extern int D_001EF660[64];
void func_001267C0(int);
void func_00126730(void)
{
    if (D_001EF768 != 0) {
        D_001EF64D = 1;
        while (D_001EF660[D_001EF764] != 0) {
            func_001267C0(D_001EF660[D_001EF764]);
            D_001EF660[D_001EF764] = 0;
            if (++D_001EF764 >= 0x40) {
                D_001EF764 = 0;
            }
        }
        D_001EF64D = 0;
    }
}
