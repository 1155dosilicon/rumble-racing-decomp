extern unsigned char D_001EF774, D_001EF64C;
extern int D_001EF884;
extern int D_001EF780[64];
void func_001267C0(int);
void func_00126560(void)
{
    if (D_001EF774 != 0) {
        D_001EF64C = 1;
        while (D_001EF780[D_001EF884] != 0) {
            func_001267C0(D_001EF780[D_001EF884]);
            D_001EF780[D_001EF884] = 0;
            if (++D_001EF884 >= 0x40) {
                D_001EF884 = 0;
            }
        }
        D_001EF64C = 0;
    }
}
