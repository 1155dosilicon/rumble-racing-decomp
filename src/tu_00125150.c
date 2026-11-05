extern int D_001EF9C0, D_001F22B8, D_001EF648;
extern unsigned char D_001EF9C4;
void func_00126830(void);
void func_001AC820(int);
unsigned char func_001AC870(void);
void func_00125120(void);
int func_00125150(int *out)
{
    unsigned char r;
    func_00126830();
    if (out != 0) {
        *out = D_001EF9C0;
    }
    if (!(D_001EF9C4 & 4)) {
        return 0;
    }
    if (D_001EF9C4 & 8) {
        return 0;
    }
    if (!(D_001EF9C4 & 0x30)) {
        D_001EF9C4 |= 0x30;
        func_001AC820(D_001EF9C0);
        r = func_001AC870();
        D_001EF648 = D_001F22B8 + 0x3390;
        D_001EF9C4 &= 0xDF;
        if (r == 0) {
            func_00125120();
        }
    }
    return 0;
}
