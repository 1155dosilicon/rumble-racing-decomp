extern int D_001EEF94, D_001EEF90, D_001EEF88, D_001EEF8C, D_001EEFA0;
int func_001201F0(int, int);
void func_00120B10(void)
{
    D_001EEF94 = 0x403;
    D_001EEF90 = 0x302;
    D_001EEF8C = 0;
    D_001EEFA0 = 0;
    D_001EEFA0 = func_001201F0(0x1010, 0x10);
    D_001EEF88 = 0x1C6F000;
    D_001EEF8C = func_001201F0(0x1C6F000, 0x10);
    if (D_001EEF8C == 0) {
        while (D_001EEF8C == 0) {
            D_001EEF88 -= 0x1000;
            D_001EEF8C = func_001201F0(D_001EEF88, 0x10);
        }
    }
}
