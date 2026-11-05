typedef struct Node {
    char pad0[0xA4];
    struct Node *next;
    int xA8;
    int (*fn)(int, struct Node *, struct Node *, int);
    char pad1[0x24];
    unsigned int xD4;
} Node;

void func_0016D9D0(Node *, Node *, unsigned int);

void func_0016D7C0(Node *a0)
{
    Node *s0;
    unsigned int s1;
    unsigned int s2;
    int s3;
    Node *s4;

    do {
        s4 = a0;
        a0 = a0->next;
        s1 = s4->xD4;
        s0 = a0;
        if (a0 != 0) {
            s3 = s1 & 0x02000000;
            do {
                s2 = s1 | s0->xD4;
                if ((s2 & 8) &&
                    (!s3 || s4->fn(7, s4, s0, 0) != 0) &&
                    (!(s0->xD4 & 0x02000000) || s0->fn(7, s0, s4, 0) != 0)) {
                    func_0016D9D0(s4, s0, s2);
                }
                s0 = s0->next;
            } while (s0 != 0);
        }
    } while (a0 != 0);
}
