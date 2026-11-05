typedef struct {
    __int128 q;
} __attribute__((aligned(16))) Q16;

void func_0016A380(char *a0, int a1, char *a2)
{
    int v1 = a1;
    if (a1 == -1) {
        v1 = 0;
        a1 = **(int **)(a0 + 0xC) - 1;
    }
    for (; v1 <= a1; v1++) {
        int i;
        *(Q16 *)(a2 + 0x30) = *(Q16 *)(*(int *)(a0 + 0xC) + v1 * 0x20 + 0x10);
        *(Q16 *)(a2 + 0x40) = *(Q16 *)(*(int *)(a0 + 0xC) + v1 * 0x20 + 0x20);
        for (i = 0; i < 4; i++) {
            char *t2 = a0 + i * 4;
            int t0 = *(int *)(*(int *)(*(int *)(t2 + 0x10) + 0x18) + v1 * 4);
            int a3;
            *(int *)(a2 + i * 4 + 0x10) = t0;
            a3 = *(int *)(t2 + 0x20);
            t0 = (a3 != 0) ? *(int *)(*(int *)(a3 + 0x18) + v1 * 4) : 0;
            *(int *)(a2 + i * 4 + 0x20) = t0;
        }
        *(int *)(a2 + 0x64) = *(int *)(a0 + 0x64);
        *(Q16 *)(a2 + 0x50) = *(Q16 *)(*(int *)(*(int *)(a2 + 0x10) + 0x10) + 0x48);
        *(float *)(a2 + 0x60) = *(float *)(*(int *)(*(int *)(a2 + 0x10) + 0x10) + 0x58);
        *(int *)(a2 + 0x68) = 0;
        *(int *)(a2 + 0xC) = 0;
        a2 += 0x80;
    }
}
