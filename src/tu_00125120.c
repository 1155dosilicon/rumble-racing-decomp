extern unsigned char D_001EF9C4;
extern int D_001EF648;
void func_00125120(void)
{
    D_001EF9C4 &= 0xEF;
    if ((D_001EF9C4 & 0x30) == 0) {
        D_001EF9C4 |= 8;
    }
    D_001EF648 = 0;
}
