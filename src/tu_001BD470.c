typedef struct {
    char pad[0x74];
    float f74;
    char pad2[0x40];
    unsigned char cB8;
    unsigned char cB9;
    char pad3[6];
    unsigned short sC0;
    char pad4[4];
    unsigned char cC6;
    unsigned char cC7;
    unsigned char cC8;
    char pad5[0xB];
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
extern void func_0016C9F0(Ent *, int);

void func_001BD470(Ent *e) {
    int i = 0;
    Ent *p = e;
    do {
        int k = p->cB8;
        int v;
        if (k == 0) {
            return;
        }
        v = p->cB9;
        switch (k) {
        case 'x':
            e->sEE = v;
            break;
        case 'y':
            e->cED = v;
            break;
        case 'z':
            if (v != 0) {
                e->cEC &= ~0x10;
                if (e->cEC & 0x20) {
                    if (e->pE4 && *e->pE4 != 0) {
                        func_00126AD0(e->pE4, 0, -1, e);
                    }
                }
            } else {
                e->cEC |= 0x10;
            }
            break;
        default:
            p = (Ent *)((char *)p + 2);
            i++;
            continue;
        }
        func_0016C9F0(e, i);
    } while (i < 4);
}
