typedef struct {
    char pad[0x68];
    int x68;
} Def;

typedef struct {
    int a;
    int b;
} Pair;

typedef struct Node {
    struct Node *next;
    unsigned int flags;
    Def *def;
    int pad0C;
    char x10[0x10];
    Pair arr[2];
} Node;

typedef struct {
    unsigned char lo : 7;
    unsigned char hi : 1;
} Bits;

typedef struct {
    char pad0[0x280];
    long long x280;
    char pad288[0xA8];
    unsigned long long x330;
    long long pad338;
    long long x340;
    char pad348[0xA8];
    unsigned long long x3F0;
    char pad3F8[0x178];
    int x570;
    int x574;
    char pad578[0x38];
    unsigned char x5B0;
    Bits x5B1;
    char pad5B2[2];
    unsigned char x5B4;
    char pad5B5[0x4B];
    unsigned long long x600;
    int x608;
    int pad60C;
    int x610;
    int x614;
} G;

extern int D_001F4B90;
extern Node *D_001F4B94;
extern void *D_001F1AA0;
extern G *D_001E9BA0;

void func_00169AF0(void *, void *, int, int, int, int);
Node *func_001C25B0(void);
void func_001C2A50(Node *);
void func_001C2A60(Node *, float);
void func_0012DF70(void);
void func_0012C340(int, int);

void func_001C2C70(Node *n)
{
    func_00169AF0(D_001F1AA0, n->x10, 0, n->def->x68, n->arr[D_001F4B90].a, n->arr[D_001F4B90].b);
}

void func_001C2CA0(void)
{
    Node *n = func_001C25B0();
    if (n != 0) {
        if (D_001F4B94 != 0) {
            n->next = D_001F4B94;
        }
        D_001F4B94 = n;
    }
}

void func_001C2CE0(void)
{
    Node *next;
    Node *prev = 0;
    Node *n = D_001F4B94;
    while (n != 0) {
        next = n->next;
        if (n->flags & 0x80000000) {
            if (prev != 0) {
                prev->next = next;
            } else {
                D_001F4B94 = next;
            }
            func_001C2A50(n);
        } else {
            prev = n;
        }
        n = next;
    }
}

void func_001C2D70(float t)
{
    Node *n;
    for (n = D_001F4B94; n != 0; n = n->next) {
        func_001C2A60(n, t);
    }
    func_001C2CE0();
    D_001F4B90 ^= 1;
}

void func_001C2DD0(void)
{
    Node *n = D_001F4B94;
    G *g = D_001E9BA0;
    g->x280 = 0x44;
    g->x330 |= 0x40000;
    g->x340 = 0x44;
    g->x3F0 |= 0x40000;
    D_001E9BA0->x5B0 = 0x40;
    D_001E9BA0->x5B4 = 0x80;
    D_001E9BA0->x5B1.hi = 1;
    D_001E9BA0->x600 |= 0x80000;
    func_0012DF70();
    g = D_001E9BA0;
    if (g->x608 != 0) {
        func_0012C340(g->x574, g->x608);
        D_001E9BA0->x610 += D_001E9BA0->x608;
        D_001E9BA0->x574 = D_001E9BA0->x570 + D_001E9BA0->x614 * 160000 + D_001E9BA0->x610 * 16;
        D_001E9BA0->x608 = 0;
    }
    for (; n != 0; n = n->next) {
        func_001C2C70(n);
    }
}

void func_001C2F00(void)
{
    Node *n = D_001F4B94;
    while (n != 0) {
        Node *next = n->next;
        func_001C2A50(n);
        n = next;
    }
    D_001F4B94 = 0;
}

void func_001C2F50(void)
{
    D_001F4B94 = 0;
}

void func_001C2F60(void)
{
    func_001C2F00();
}
