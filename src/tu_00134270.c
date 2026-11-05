typedef struct Node {
    struct Node *next;
    int x4, x8;
    int xc;
} Node;

extern Node *D_001F0F14;
void func_001304B0(Node *);

void func_00134270(void)
{
    Node *p = D_001F0F14;
    Node *next;
    Node *prev = 0;
    while (p != 0) {
        next = p->next;
        if (p->xc & 0x20000000) {
            if (prev != 0) {
                prev->next = next;
            } else {
                D_001F0F14 = next;
            }
            func_001304B0(p);
        } else {
            prev = p;
        }
        p = next;
    }
}
