/* @rodata 0x001E94C0 */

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

extern int func_0016D0A0(unsigned char, Ent *, void *, int);
extern int func_001BD3C0(Ent *, void *, int);
extern void func_001BD470(Ent *);
extern int func_001BD580(Ent *, Ent *);
extern unsigned char func_001BD620(unsigned char, short, Ent *);

int func_001BD6A0(unsigned char cmd, Ent *e, void *p2, int p3) {
    int ret;
    switch (cmd) {
    case 1:
        ret = 0x100;
        break;
    case 2:
        ret = func_001BD3C0(e, p2, p3);
        break;
    case 7:
        if (e->xF0 > 0) {
            ret = 0;
        } else {
            ret = (e->cEC & 0x10) ? 0 : func_001BD620(e->cED, e->sEE, (Ent *)p2);
        }
        break;
    case 8:
        ret = func_001BD580(e, (Ent *)p2);
        break;
    case 6:
        if (e->pairs[0].k != 0) {
            func_001BD470(e);
        }
        if (e->xF0 > 0) {
            e->xF0 -= (int)p2;
            if (e->xF0 < 0) {
                e->xF0 = 0;
            }
        }
        ret = 0;
        break;
    case 3:
    case 4:
    case 5:
    case 9:
        ret = 0;
        break;
    default:
        ret = func_0016D0A0(cmd, e, p2, p3);
        break;
    }
    return ret;
}
