typedef struct Node {
    struct Node *next;
} Node;

extern Node *D_001F0F14;
void func_00131E30(Node *, float);
void func_00134680(float);
void func_00134270(void);

void func_00134830(float f)
{
    Node *p;
    for (p = D_001F0F14; p != 0; p = p->next) {
        func_00131E30(p, f);
    }
    func_00134680(f);
    func_00134270();
}
