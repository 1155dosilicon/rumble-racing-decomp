typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
    char pad1[0xC];
    int xB0;
    char pad2[0x20];
    unsigned int xD4;
} Node;

extern Node *D_001F25F8;
extern int D_001F22A0;
extern int D_001F25F0;
extern int D_001F22A4;
extern void *D_001F2460;
extern void *D_001F245C;

void func_0016C5F0(Node *);
void func_0016C2C0(void);
void func_00121720(void *);

void func_0016BCD0(void)
{
    Node *p;
    for (p = D_001F25F8; p != 0; p = p->next) {
        if (p->xB0 != 0) {
            p->xD4 |= 0x10000000;
            func_0016C5F0(p);
        }
    }
    func_0016C2C0();
    func_0016C2C0();
    D_001F22A0 = 0;
    D_001F25F0 = 0;
    D_001F22A4 = 0;
    func_00121720(D_001F2460);
    func_00121720(D_001F245C);
}
