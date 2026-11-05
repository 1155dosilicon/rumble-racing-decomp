/* @rodata 0x001E9490 */

typedef struct {
    unsigned char k;
    unsigned char v;
} Pair;

typedef struct {
    char pad[0x74];
    float f74;
    char pad2[0x40];
    Pair pairs[4];
    unsigned short sC0;
    char pad3[4];
    unsigned char cC6;
    unsigned char cC7;
    unsigned char cC8;
    char pad4[0xB];
    unsigned int flagsD4;
    int xD8;
    char *pDC;
    int xE0;
    char *pE4;
    int xE8;
    unsigned char cEC;
    unsigned char cED;
    short sEE;
    int xF0;
    int xF4;
} Ent;

extern void func_00126AD0(char *, int, int, Ent *);
extern void func_0016C5F0(Ent *);

int func_001BD580(Ent *e, Ent *o) {
    e->xF0 = e->xF4;
    if (e->cEC & 1) {
        o->flagsD4 |= 0x10000000;
        func_0016C5F0(o);
    }
    if (e->cEC & 2) {
        if (e->pDC) {
            func_00126AD0(e->pDC, 0, o->sC0 & 0x7FFF, e);
        }
    } else {
        func_0016C5F0(e);
    }
    return 0;
}

unsigned char func_001BD620(unsigned char type, short val, Ent *o) {
    int v;
    switch (type) {
    case 0:
    case 6:
    case 7:
        break;
    case 1:
    case 8:
        v = o->cC6;
        break;
    case 2:
        v = o->sC0;
        break;
    case 3:
        v = o->cC7;
        break;
    case 4:
        v = o->cC8;
        break;
    case 5:
        v = o->cC8;
        val &= 1 << v;
        break;
    }
    return v == val;
}
