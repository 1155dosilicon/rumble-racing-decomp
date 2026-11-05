typedef struct { char pad[0x9C]; void *a; void *b; } N;
void func_00121230(void *);
void func_001A8B70(N *p)
{
    if (p->b) func_00121230(p->b);
    if (p->a) func_00121230(p->a);
    func_00121230(p);
}
