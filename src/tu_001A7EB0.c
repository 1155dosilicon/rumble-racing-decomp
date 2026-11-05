typedef struct { unsigned long long a; unsigned long long b; } Q;
typedef struct { int a; Q *b; } S;
void func_00109620(int);
void func_001A7EB0(S *p)
{
    p->b[p->a - 1].a &= 0xFFFFFFFF8FFFFFFFLL;
    while (!(*(volatile unsigned int *)0x1000E010 & 4)) {}
    func_00109620(0);
    *(volatile unsigned int *)0x1000A020 = 0;
    *(volatile unsigned int *)0x1000A030 = (unsigned int)p->b;
    *(volatile unsigned int *)0x1000E010 = 4;
    *(volatile unsigned int *)0x1000A000 = 0x105;
}
