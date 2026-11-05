typedef union {
    __int128 q;
    struct {
        int a, b, c, d;
    } w;
} Q16;

extern Q16 D_001F2440;
extern Q16 D_001F2430;

void func_001697C0(void)
{
    D_001F2440.q = 0;
    D_001F2440.w.d = 0x6C918000;
    D_001F2430.q = 0;
    D_001F2430.w.d = 0x17000000;
}
