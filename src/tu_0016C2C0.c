typedef struct Node {
    char pad0[0xA0];
    struct Node *next;
    char pad1[0x8];
    void (*fn)(int, struct Node *, int, int);
    int id;
    char pad2[0x20];
    unsigned int xD4;
} Node;

extern Node *D_001F25F8;
extern Node *D_001F25F4;

void func_00127720(Node *);
void func_0016BBE0(Node *);

void func_0016C2C0(void)
{
    Node *s0 = 0;
    Node *s2 = D_001F25F8;

    while (s2 != 0) {
        Node *s1 = s2;
        s2 = s2->next;
        if (s1->id <= 0) {
            if (s1->id == -1) {
                if (s1->xD4 & 0x40000000) {
                    func_00127720(s1);
                }
                s1->fn(5, s1, 0, 0);
                if ((s0 != 0 ? (s0->next = s1->next) : (D_001F25F8 = s1->next)) == 0) {
                    D_001F25F4 = s0;
                }
                func_0016BBE0(s1);
            } else {
                s1->id = -1;
            }
        } else {
            s0 = s1;
        }
    }
}
