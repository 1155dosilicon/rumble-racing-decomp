typedef struct { char *d; char p[0x18]; int c; int e; int n; } B;
void *func_00120E60(int, int, int);
void func_00120330(void *, void *, int);
B *func_001ABAE0(void *src, int n, int c, int e, int t)
{
    B *b;
    int size = n + 0x40;
    int m = size & 0x3F;
    if (m) size += 0x40 - m;
    b = func_00120E60(size, t, 0x40);
    if (b) {
        b->d = (char *)b + 0x40;
        b->c = c;
        b->e = e;
        b->n = n;
        func_00120330((char *)b + 0x40, src, n);
    }
    return b;
}
