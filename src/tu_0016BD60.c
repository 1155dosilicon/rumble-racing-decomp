typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
    char pad1[0x8];
    void (*fn)(int, struct Node *, int, int);
    int xB0;
} Node;

extern Node *D_001F25F8;

void func_0016BD60(int a0, int a1, int a2)
{
    Node *p;
    for (p = D_001F25F8; p != 0; p = p->next) {
        if (p->xB0 > 0) {
            p->fn(a0, p, a1, a2);
        }
    }
}
