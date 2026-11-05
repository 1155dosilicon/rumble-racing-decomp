typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
    char pad1[0xC];
    int id;
    char pad2[0xC];
    unsigned short xC0;
} Node;

extern Node *D_001F25F8;

void func_00127410(void);
void func_001343A0(void);
void func_001BDB50(void);
int func_0016C700(Node *, int, int, int);

void func_0016C770(int a0, int a1, int a2)
{
    Node *p;
    switch (a1) {
    case 0x7E:
        func_00127410();
        return;
    case 0x66:
        func_001343A0();
        return;
    case 0x7F:
        func_001BDB50();
        break;
    }
    for (p = D_001F25F8; p != 0; p = p->next) {
        if (p->xC0 == a0 && p->id != 0) {
            func_0016C700(p, a1, a2, 1);
        }
    }
}
