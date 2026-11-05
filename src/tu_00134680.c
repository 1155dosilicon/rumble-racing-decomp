typedef struct Node {
    struct Node *next;
} Node;

extern Node *D_001F0F10;
void func_001343D0(Node *, float);

void func_00134680(float f)
{
    Node *p;
    for (p = D_001F0F10; p != 0; p = p->next) {
        func_001343D0(p, f);
    }
}
