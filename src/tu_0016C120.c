typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
} Node;

extern Node *D_001F25F8;
extern Node *D_001F25F4;

void func_0016C120(Node *a0)
{
    if (D_001F25F4 != 0) {
        D_001F25F4->next = a0;
        D_001F25F4 = a0;
    } else {
        D_001F25F8 = a0;
        D_001F25F4 = a0;
    }
    a0->next = 0;
}
