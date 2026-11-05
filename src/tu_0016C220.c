typedef struct Node {
    char pad0[0xAC];
    int (*fn)(int, struct Node *, void *, int);
    int id;
    char pad1[0x20];
    unsigned int xD4;
} Node;

extern int D_001F25F0;

Node *func_0016BB60(int);
void func_0016C120(Node *);

Node *func_0016C220(int (**a0)(int, Node *, void *, int))
{
    Node *s0 = func_0016BB60((*a0)(1, 0, 0, 0));
    s0->fn = *a0;
    s0->id = ++D_001F25F0;
    s0->fn(2, s0, a0, 0);
    func_0016C120(s0);
    s0->xD4 |= 0x40000000;
    return s0;
}
