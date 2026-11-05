int func_00100640(void *, int, int, int, int, int);
int func_00100828(void *, int, int, int, int, int, int, int, long long, long long, long long);
void func_00122810(void);
void func_00109620(int);
void func_00122590(void)
{
    char tag[0x10];
    char a[0x80];
    char b[0x60];
    int n;
    n = func_00100640(a, 0, 0x200, 0x1C0, 0, 0);
    n += func_00100828(b, 0, 0x700, 0x720, 0x200, 0x1C0, 0, 0, 0, 0, 0);
    ((long long *)tag)[0] = (long long)n | 0x1000000000008000LL;
    ((long long *)tag)[1] = 0xE;

    func_00122810();
    func_00109620(0);
    *(volatile int *)0x1000A020 = n + 1;
    *(volatile int *)0x1000A010 = (int)tag;
    *(volatile int *)0x1000E010 = 4;
    *(volatile int *)0x1000A000 = 0x101;
    while ((*(volatile int *)0x1000E010 & 4) == 0) {
    }
}
