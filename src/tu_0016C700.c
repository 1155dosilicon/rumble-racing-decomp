typedef struct {
    unsigned char a;
    unsigned char b;
} Pair;

typedef struct {
    char pad[0xB8];
    Pair p[4];
} Node;

int func_0016C680(Node *, unsigned char, unsigned char);

int func_0016C700(Node *a0, unsigned char a1, unsigned char a2, int a3)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (a0->p[i].a == 0) {
            a0->p[i].a = a1;
            a0->p[i].b = a2;
            return 1;
        }
    }
    if (a3 != 0) {
        return func_0016C680(a0, a1, a2);
    }
    return 0;
}
