typedef struct Node {
    struct Node *next;
} Node;

extern Node *D_001F0F14;
Node *func_001300F0(void);

Node *func_00134230(void)
{
    Node *p = func_001300F0();
    if (p == 0) {
        return 0;
    }
    if (D_001F0F14 != 0) {
        p->next = D_001F0F14;
    }
    D_001F0F14 = p;
    return p;
}
