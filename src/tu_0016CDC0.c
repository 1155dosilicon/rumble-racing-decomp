typedef struct Node {
    char pad0[0xD4];
    unsigned int xD4;
} Node;

void func_0016C5F0(Node *);

int func_0016CDC0(Node *a0, int a1)
{
    if (a0->xD4 & 0x04000000) {
        return 0;
    }
    a0->xD4 |= 0x04000000;
    if (a1 != 0) {
        func_0016C5F0(a0);
    }
    return 1;
}
