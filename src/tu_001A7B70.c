typedef struct { int a; int b; int c; int d; } S;
int func_00120E60(int, int, int);
void func_001A7B70(S *p)
{
    p->b = func_00120E60(0xA820, 1, 0x10);
    p->d = func_00120E60(0x1C000, 1, 0x10);
}
