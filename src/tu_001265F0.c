typedef struct { char p[0x10]; unsigned char x10; char q[0xc7]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001EF774, D_001EF9C4;
void func_00126560(void);
void func_001265F0(void)
{
    if (D_001EF774 != 0) {
        if (!(D_001EF9C4 & 0x40)) {
            D_001EF9E0[D_001EF9DC].x10 = 1;
        }
        func_00126560();
        D_001EF774 = 0;
    }
}
