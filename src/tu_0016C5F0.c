typedef struct Node {
    char pad0[0xB0];
    int id;
    char pad1[0x1A];
    short xCE;
    char pad2[4];
    unsigned int xD4;
    int xD8;
    int xDC;
    int xE0;
} Node;

void func_00126AD0(int, int, int, Node *);
void func_001ADAF0(int);

void func_0016C5F0(Node *a0)
{
    if (a0->id != 0) {
        if (!(a0->xD4 & 0x20000000) && a0->xE0 != 0) {
            func_00126AD0(a0->xE0, !(a0->xD4 & 0x10000000), -1, a0);
        }
        if (a0->xD4 & 0x01000000) {
            func_001ADAF0(a0->xCE);
        }
        a0->id = 0;
    }
}
