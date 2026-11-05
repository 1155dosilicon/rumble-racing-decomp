typedef struct { char pad[0x80]; } E;
typedef struct { char pad[0x80]; E *e; int n; } T;
void func_001AA990(T *, E *);
void func_001AB220(T *t)
{
    int i;
    for (i = 0; i < t->n; i++) func_001AA990(t, &t->e[i]);
}
