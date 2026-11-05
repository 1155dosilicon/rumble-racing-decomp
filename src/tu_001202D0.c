extern int D_001EEF80;
void func_00118A50(int);
void func_001202D0(char *p)
{
    if (p != 0) {
        int size = ((int *)p)[-1];
        unsigned char pad = *(unsigned char *)(size + (int)p);
        func_00118A50(((int *)p)[-2]);
        D_001EEF80 = D_001EEF80 - size - 9 - pad;
    }
}
