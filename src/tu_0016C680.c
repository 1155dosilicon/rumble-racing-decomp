typedef struct Node {
    char pad0[0xB0];
    int id;
} Node;

typedef struct {
    unsigned char a;
    unsigned char b;
    short c;
    Node *node;
    int id;
} Entry;

extern int D_001F2464;
extern Entry D_001F2470;

int func_0016C680(Node *a0, int a1, int a2)
{
    Entry *p;
    int mask;
    if (D_001F2464 == 0xFFFF) {
        return 0;
    }
    p = &D_001F2470;
    for (mask = 1; (D_001F2464 & mask) != 0; p++, mask <<= 1) {
    }
    D_001F2464 |= mask;
    p->node = a0;
    p->a = a1;
    p->b = a2;
    p->id = a0->id;
    p->c = 600;
    return 1;
}
