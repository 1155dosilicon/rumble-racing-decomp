typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
    char pad1[0x8];
    int (*fn)(int, struct Node *, int, int);
    char pad2[0x10];
    unsigned short xC0;
} Node;

extern Node *D_001F25F8;

int func_0016C970(int a0, int a1)
{
    Node *p;
    for (p = D_001F25F8; p != 0; p = p->next) {
        if (p->xC0 == a0) {
            return p->fn(9, p, a1, 0);
        }
    }
    return 0;
}
