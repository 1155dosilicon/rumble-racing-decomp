typedef struct Node {
    char pad0[0xB0];
    int id;
} Node;

Node *func_0016C150(void *);

int func_0016C1F0(void *a0)
{
    Node *v0 = func_0016C150(a0);
    if (v0 != 0) {
        return v0->id;
    }
    return -2;
}
