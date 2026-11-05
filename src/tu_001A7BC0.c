typedef struct { int a; int b; int c; int d; } S;
void func_00121230(int);
void func_001A7BC0(S *p)
{
    func_00121230(p->b);
    p->b = 0;
    func_00121230(p->d);
    p->d = 0;
}
