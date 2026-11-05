typedef struct Node {
    char pad0[0xA0];
    struct Node *nextA0;
    char pad1[0xB0 - 0xA4];
    int xB0;
    char pad2[0xC0 - 0xB4];
    unsigned short idC0;
    char pad3[0xC6 - 0xC2];
    unsigned char stateC6;
} Node;

extern Node *func_0016BCC0(void);
extern void func_0014BB50(Node *);

void func_001BDAD0(int id) {
    Node *n = func_0016BCC0();
    while (n != 0) {
        if (n->idC0 == id) {
            if (n->xB0 != 0 && n->stateC6 == 2) {
                func_0014BB50(n);
            }
            return;
        }
        n = n->nextA0;
    }
}

void func_001BDB50(int a0, int a1) {
    switch (a1) {
    case 0x7F:
        func_001BDAD0(a0);
        break;
    }
}
