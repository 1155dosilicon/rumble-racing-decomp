typedef struct { int a; int b; int c; int d; } S;
typedef struct { int x; S s; } H;
extern H *D_001ECE10;
int func_00120E60(int, int, int);
void func_001A7B70(S *);
void func_001A8110(void)
{
    func_001A7B70(&D_001ECE10->s);
    D_001ECE10->x = func_00120E60(0x810, 1, 0x40);
}
