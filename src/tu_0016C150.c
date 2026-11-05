typedef struct Node {
    char pad0[0xAC];
    int (*fn)(int, struct Node *, void *, int);
    int id;
} Node;

extern int D_001F25F0;

Node *func_0016BB60(int);
void func_0016C120(Node *);

Node *func_0016C150(int (**a0)(int, Node *, void *, int))
{
    Node *s0 = func_0016BB60((*a0)(1, 0, 0, 0));
    if (s0 == 0) {
        return 0;
    }
    s0->fn = *a0;
    s0->id = ++D_001F25F0;
    s0->fn(2, s0, a0, 0);
    func_0016C120(s0);
    return s0;
}
