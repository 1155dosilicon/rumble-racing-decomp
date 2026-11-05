typedef struct {
    char pad[0x24];
    int x24;
    unsigned char c28;
    unsigned char c29;
    short s2A;
    float f2C;
} Def;

typedef struct {
    int x0;
    int x4;
    Def *def;
} Param2;

typedef struct {
    char pad[0x74];
    float f74;
    char pad2[0x5C];
    unsigned int flagsD4;
    char pad3[0x14];
    unsigned char cEC;
    unsigned char cED;
    short sEE;
    int xF0;
    int xF4;
} Ent;

extern int func_0016D0A0(unsigned char, Ent *, void *, int);

inline int F(float f) {
    int r;
    asm {
        cvt.w.s f, f
        mfc1 r, f
    }
    return r;
}

int func_001BD3C0(Ent *e, Param2 *p2, int p3) {
    Def *d;
    func_0016D0A0(2, e, p2, p3);
    d = p2->def;
    e->f74 = 0.000015258789f * (float)d->x24;
    e->cED = d->c29;
    e->sEE = d->s2A;
    e->cEC = d->c28;
    e->xF0 = 20;
    e->xF4 = F(1200.0f * d->f2C);
    e->flagsD4 |= 0x2000000;
    return 0;
}
