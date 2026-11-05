typedef struct { char p[0x10]; unsigned char x10; char q[0xc3]; unsigned char xd4; char r[3]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001EF9C4, D_001EF774;
extern signed char D_001F2145;
extern int D_001EF9B8, D_001F22C0, D_001EF9C0, D_001EF9B4;
void func_00126830(void);
void func_001259C0(void);
void func_001262C0(int);
void func_001263D0(void)
{
    func_00126830();
    if (D_001EF9B8 != 0 && D_001EF9B8 < D_001F22C0) {
        D_001EF9B8 = 0;
        func_001259C0();
        if (D_001EF9C4 & 0x40) {
            D_001EF9C4 = 0;
            D_001EF9C0 = -1;
        }
        D_001EF9E0[D_001EF9DC].xd4 = 5;
        if (D_001F2145 == -1 || D_001EF9B4 != 0) {
            if (D_001EF774 == 2 || D_001EF774 == 0) {
                D_001EF9E0[D_001EF9DC].x10 = 1;
                func_001262C0(1);
            }
        }
    }
}
