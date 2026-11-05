typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
    char pad1[0x8];
    void (*fn)(int, struct Node *, int, int);
    int xB0;
    char pad2[0x10];
    short xC4;
} Node;

extern Node *D_001F25F8;

void func_0016BDE0(void)
{
    Node *p;
    for (p = D_001F25F8; p != 0; p = p->next) {
        if (p->xB0 > 0 && p->xC4 < 0) {
            p->fn(4, p, 0, 0);
        }
    }
}
