typedef struct { char pad[0x80]; } E;
typedef struct { char pad[0x80]; E *e; int n; } T;
void func_001AA7B0(T *, E *, float);
void func_001AA910(T *t, float f)
{
    int i;
    for (i = 0; i < t->n; i++) func_001AA7B0(t, &t->e[i], f);
}
