extern unsigned char D_001EF774;
unsigned int func_001AC8A0(void);
unsigned char func_00125580(void)
{
    int r;
    if (D_001EF774 == 3 || D_001EF774 == 4) {
        return 0;
    }
    if (D_001EF774 != 0) {
        r = func_001AC8A0() < 0x919 ? (unsigned char)0 : (unsigned char)1;
    } else {
        r = (unsigned char)1;
    }
    return r;

}
