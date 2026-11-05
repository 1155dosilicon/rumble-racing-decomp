extern int D_001F2440[4];
extern int D_001F2430[4];

void func_001697E0(int, int, int, int, int, int);
void func_0012C290(void *, int);

void func_00169AF0(int a0, int a1, int a2, int a3, int t0, int t1)
{
    int s0, s1;
    func_001697E0(a0, a1, a2, a3, t0, t1);
    s0 = a3 + 0x10;
    s1 = *(int *)(a3 + 8);
    while (s1 != 0) {
        func_0012C290(D_001F2440, 1);
        func_0012C290((void *)s0, 0x67);
        func_0012C290((void *)t0, 0x18);
        func_0012C290((void *)t1, 0x12);
        func_0012C290(D_001F2430, 1);
        s1--;
        t0 += 0x180;
        s0 += 0x7F0;
    }
}
