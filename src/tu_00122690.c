extern char D_001EF050[16];
extern char D_001EF1D0[16], D_001EF340[16];
extern int D_001EF384;
extern short D_001EF380;
void func_001001E0(void);
void func_001000C0(int, int, int, int);
void func_00101BF0(void *, int, int, int, int, int, int);
int func_00100A18(int);
void func_00122590(void);
int func_00122690(void)
{
    func_001001E0();
    func_001000C0(0, 1, 2, 1);
    func_00101BF0(D_001EF050, 1, 0x200, 0xE0, 2, 0x31, 0);
    *(long long *)D_001EF1D0 = 0x3F80000080201010LL;
    *(long long *)D_001EF340 = 0x3F80000080201010LL;
    D_001EF384 = 0;
    D_001EF380 = !func_00100A18(0);
    func_00122590();
    return 0;
}
