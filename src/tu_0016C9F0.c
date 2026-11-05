typedef struct {
    unsigned char a;
    unsigned char b;
} Pair;

typedef struct {
    char pad[0xB8];
    Pair p[4];
} Obj;

void func_0016C9F0(Obj *a0, int a1)
{
    for (a1 = a1 + 1; a1 < 4; a1++) {
        a0->p[a1 - 1] = a0->p[a1];
    }
    a0->p[a1 - 1].a = 0;
}
