extern int D_001EEF8C, D_001EEFA0;
void func_001202D0(int);
void func_00120AC0(void)
{
    if (D_001EEF8C != 0) {
        func_001202D0(D_001EEF8C);
    }
    if (D_001EEFA0 != 0) {
        func_001202D0(D_001EEFA0);
    }
    D_001EEF8C = 0;
    D_001EEFA0 = 0;
}
