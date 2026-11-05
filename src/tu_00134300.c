typedef struct Node {
    struct Node *next;
    char pad1[0x24];
    int x28;
    char pad2[0x20];
    int x4c;
} Node;

extern Node *D_001F0F10;

void func_00134300(int x)
{
    Node *p;
    for (p = D_001F0F10; p != 0; p = p->next) {
        if (p->x4c == x) {
            p->x28 &= ~4;
            break;
        }
    }
}
