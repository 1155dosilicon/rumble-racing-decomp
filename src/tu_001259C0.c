extern volatile signed char D_001EF9D4;
extern int D_001EF9B8;
extern unsigned char D_001EF9BC, D_001EF9C4;
void func_001ACA20(void);
void func_001259C0(void)
{
    if (D_001EF9D4 == 0) {
        D_001EF9D4 = 1;
        func_001ACA20();
        D_001EF9B8 = 0;
        D_001EF9BC = 0;
        D_001EF9C4 &= 0xDF;
        D_001EF9C4 |= 8;
    }
}
