void func_001A8190(char *dst, unsigned int src, int n)
{
    char *q;
    unsigned int a;
    q = (char *)(((unsigned int)dst & 0x0FFFFFFF) | 0x20000000);
    a = src & 0x0FFFFFFF;
    while (n > 0) {
        int c = n <= 0xFFFF0 ? n : 0xFFFF0;
        int qwc;
        int size;
        *(__int128 *)q = 0;
        n -= c;
        *(unsigned long long *)q = (long long)((((c + 15) / 16) << 4) / 16) | (long long)(n ? 3 : 0) | ((unsigned long long)a << 32);
        a += c;
        q += 16;
    }
}
