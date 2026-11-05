typedef struct { int a; int b; int c; int d; } S;
typedef struct { int x; S s; } H;
extern H *D_001ECE10;
void func_00121230(int);
void func_001A7BC0(S *);
void func_001A8150(void)
{
    func_001A7BC0(&D_001ECE10->s);
    func_00121230(D_001ECE10->x);
    D_001ECE10->x = 0;
}
