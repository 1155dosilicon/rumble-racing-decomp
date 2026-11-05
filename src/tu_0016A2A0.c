int func_00169E00(int, int, int);
void func_0016A030(int *);
void func_00127B10(int *);

void func_0016A2A0(int *a0)
{
    int s0 = a0[0];
    unsigned int s1 = 0;
    int s2 = s0 + *(int *)(s0 + 4);
    int s3;
    int s4 = s0;
    for (; s1 < *(unsigned int *)(s0 + 8); s1++) {
        s3 = *(int *)(s4 + 0x10);
        *(int *)(s4 + 0x14) = func_00169E00(s2, s3, a0[8] * 100000 + s1);
        s2 += s3;
        s4 += 8;
    }
    a0[1] = 0;
    a0[2] = (int)func_0016A030;
    func_00127B10(a0);
}
