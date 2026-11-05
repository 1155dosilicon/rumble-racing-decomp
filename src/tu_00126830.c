extern int D_001EF994;
extern int D_001EF890[64];
void func_00125090(int);
void func_00126830(void)
{
    while (D_001EF890[D_001EF994] != 0) {
        func_00125090(D_001EF890[D_001EF994]);
        D_001EF890[D_001EF994] = 0;
        if (++D_001EF994 >= 0x40) {
            D_001EF994 = 0;
        }
    }
}
