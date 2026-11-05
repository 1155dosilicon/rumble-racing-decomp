typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
    char pad1[0xC];
    int id;
    char pad2[0x14];
    unsigned char xC8;
} Node;

extern Node *D_001F25F8;

int func_0016C700(Node *, int, int, int);

void func_0016C8E0(int a0, int a1, int a2)
{
    Node *p;
    for (p = D_001F25F8; p != 0; p = p->next) {
        if (p->xC8 == a0 && p->id != 0) {
            func_0016C700(p, a1, a2, 1);
        }
    }
}
