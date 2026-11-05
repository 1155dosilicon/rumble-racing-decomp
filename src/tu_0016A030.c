void func_00169FC0(int, int);

void func_0016A030(int *a0)
{
    if (a0[7] == 0x6F336461) {
        int s0 = a0[0];
        unsigned int s1 = 0;
        int s2 = s0 + *(int *)(s0 + 4);
        int s3;
        int s4 = s0;
        for (; s1 < *(unsigned int *)(s0 + 8); s1++) {
            s3 = *(int *)(s4 + 0x10);
            func_00169FC0(s2, s3);
            s2 += s3;
            s4 += 8;
        }
    } else {
        func_00169FC0(a0[1], a0[9]);
    }
}
