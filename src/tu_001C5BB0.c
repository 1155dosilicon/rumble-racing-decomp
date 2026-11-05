typedef struct {
    char pad[6];
    unsigned char x6;
    char rest[0x15];
} E;

extern E D_001EAC80[0x24];

static int func_001C5BB0(int k)
{
    int i;
    for (i = 0; i < 0x24; i++) {
        if (k == D_001EAC80[i].x6) {
            return i;
        }
    }
    return -1;
}

typedef struct {
    char pad[0xD4];
    float xD4;
} Cx;

typedef struct {
    char pad[0x78];
    int x78;
} N;

typedef struct Obj {
    int x0;
    void (*x4)(struct Obj *);
    void (*x8)(struct Obj *);
    Cx *xC;
    N **x14Pad;
    N **x14;
    char pad18[0x8];
    int x20;
    char pad24[0x178];
    unsigned int x19C;
} Obj;

typedef struct {
    Obj *a;
    Obj *b;
    int pad[3];
} Ent;

typedef struct {
    char pad[0x738];
    Ent e[3];
} G;

typedef struct {
    char x0;
    char x1;
    char x2;
    char x3;
    int x4;
} P;

extern G *D_001F28FC;
extern P D_001F2170[4];
extern unsigned char D_001F4B9C;
extern int D_001F4BF0;

Obj *func_0017EBD0(int, int *, unsigned short, int, int *);
void func_00134270(void);
int func_00164530(int);
void func_001644A0(int);
void func_00121230(Obj *);

inline void vzero(int *p)
{
    asm {
        .set noreorder
        sqc2 vf0, 0(p)
        .set reorder
    }
}

void func_001C5BF0(int i, int mode)
{
    if (mode == 0) {
        int v[4] __attribute__((aligned(16)));
        Obj *o = D_001F28FC->e[i].a;
        int id = i + 0x2710;
        int x0 = o->x0;
        unsigned int u = o->x20 - 0x2710;
        unsigned int q = u / 3;
        int r = u - q * 3;
        D_001F2170[i].x2 = func_001C5BB0(q);
        D_001F2170[i].x3 = r;
        vzero(v);
        D_001F28FC->e[i].b = func_0017EBD0(0, v, id, x0, &D_001F4BF0);
        D_001F28FC->e[i].b->x19C &= ~1;
        (*D_001F28FC->e[i].b->x14)->x78 |= 1;
        if (D_001F4B9C != 0) {
            D_001F28FC->e[i].b->xC->xD4 = 0.40625f;
            D_001F4B9C--;
        } else {
            D_001F28FC->e[i].b->xC->xD4 = 0.15625f;
        }
    } else if (mode == 1 || mode == 2) {
        Obj *o = D_001F28FC->e[i].b;
        if (o != 0) {
            o->x4(o);
            D_001F28FC->e[i].b = 0;
            func_00134270();
        }
        if (mode == 1) {
            if (func_00164530(i + 2) != 0) {
                func_001644A0(i + 2);
            }
        }
        o = D_001F28FC->e[i].a;
        if (o != 0) {
            o->x8(o);
            func_00121230(D_001F28FC->e[i].a);
            D_001F28FC->e[i].a = 0;
        }
    }
}
