typedef struct {
    int n;
    int i;
    void *v;
} S;

void func_00121230(void *);

void func_00134B40(S *p)
{
    func_00121230(p->v);
    func_00121230(p);
}
