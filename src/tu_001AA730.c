typedef struct { char pad[0x60]; void *m; char pad2[0x1C]; } E;
typedef struct { char pad[0x80]; E *e; int n; } T;
void func_00121230(void *);
void func_001AA730(T *t)
{
    int i;
    if (t->e) {
        for (i = 0; i < t->n; i++) func_00121230(t->e[i].m);
        func_00121230(t->e);
    }
    func_00121230(t);
}
