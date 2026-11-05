typedef struct Node {
    struct Node *next;
    char pad1[0x24];
    int x28;
} Node;

extern Node *D_001F0F10;

void func_00134340(int idx)
{
    if (idx >= 0 && idx < 3) {
        Node *p = D_001F0F10;
        int mask = 8 << idx;
        for (; p != 0; p = p->next) {
            if (p->x28 & mask) {
                p->x28 &= ~4;
            }
        }
    }
}
