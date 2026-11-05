typedef struct { char pad[0x78]; int f; int pad2; } E;
typedef struct { char pad[0x80]; E *e; int n; } T;
E *func_001AA610(T *t)
{
    int i;
    for (i = 0; i < t->n; i++) {
        if (t->e[i].f & 1) return &t->e[i];
    }
    return 0;
}
