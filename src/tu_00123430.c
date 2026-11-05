typedef struct { char p0[4]; int x4; char p8[0x24]; } P;
extern P D_001EF390[8];
void func_001233B0(int);
void func_00123430(int i, int on)
{
    if (on != 0) {
        D_001EF390[i].x4 = 1;
    } else {
        func_001233B0(i);
        D_001EF390[i].x4 = 0;
    }
}
