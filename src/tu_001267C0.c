extern volatile int D_001EF990;
extern int D_001EF890[64];
void func_00125090(int);
void func_001267C0(int a)
{
    if (D_001EF890[D_001EF990] != 0) {
        func_00125090(a);
        return;
    }
    D_001EF890[D_001EF990] = a;
    if (++D_001EF990 >= 0x40) {
        D_001EF990 = 0;
    }
}
