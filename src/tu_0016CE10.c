typedef struct {
    int x0;
    short x4;
    short x6;
    char pad0[0xA0];
    int xA8;
    char pad1[0x14];
    unsigned short xC0;
    short xC2;
    short xC4;
    char pad2[0xE];
    unsigned int xD4;
    int xD8;
    int xDC;
} Node;

void func_00152D30(int, int);
void func_00126AD0(int, int, int, Node *);

int func_0016CE10(unsigned char a0, Node *a1, Node *a2, int a3)
{
    int dmg;
    int id;

    if (a2 != 0 && a3 == 1) {
        func_00152D30(a1->xA8, a2->xA8);
    }
    if (!(a1->xD4 & 4)) {
        if (a0 == 10) {
            dmg = a2->x4;
            id = a2->x0;
        } else if (a2 != 0) {
            dmg = a2->xC2;
            id = a2->xC0;
        } else {
            dmg = 0;
            id = 0;
        }
        if (dmg > 0) {
            a1->xD4 |= 0x08000000;
            a1->xC4 -= dmg;
            if (a1->xDC != 0) {
                func_00126AD0(a1->xDC, a1->xC4 < 0, id & 0x7FFF, a1);
            }
        }
    }
    return 0;
}
