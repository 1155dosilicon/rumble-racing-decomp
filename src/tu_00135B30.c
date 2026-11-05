typedef struct {
    char pad[0x104];
    void *x104;
    int x108;
} S;

void func_001CD740(void *);

void func_00135B30(S *p)
{
    if (p->x108 != 0 && p->x104 != 0) {
        func_001CD740(p->x104);
    }
    p->x108 = 0;
}
