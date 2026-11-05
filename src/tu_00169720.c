void func_00169720(int a0, int a1, int a2)
{
    int i;
    for (i = 0; i < 4; i++) {
        int *p = (int *)(a0 + i * 4);
        int v = *(int *)(a2 + p[4] * 4);
        if (v != 0) {
            p[4] = *(int *)(v + 0xC);
        } else {
            p[4] = 0;
        }
        v = (p[8] >= 0) ? *(int *)(a2 + p[8] * 4) : 0;
        if (v != 0) {
            p[8] = *(int *)(v + 0xC);
        } else {
            p[8] = 0;
        }
    }
    if (*(int *)(a0 + 0xC) != 0) {
        *(int *)(a0 + 0xC) = a0 + (*(int *)(a0 + 0xC) + 0x10);
    }
}
