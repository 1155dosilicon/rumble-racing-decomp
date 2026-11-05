typedef struct {
    int x0;
    unsigned char x4;
    char pad[0xF];
    unsigned int x14;
} ActHdr;

typedef struct {
    int a;
    int b;
} Pair8;

typedef struct {
    unsigned int count;
    Pair8 items[1];
} List8;

typedef struct {
    void *x0;
    int x4;
    int x8;
    char pad[0x14];
    int x20;
    int x24;
} Param;

typedef struct {
    int x0;
    List8 *x4;
    ActHdr *x8;
    Param *xC;
} Local;

extern unsigned char D_001F21BF;

char *func_00127D30(void *, int, int, int);
void func_0015D7B0(Param *);
void func_0017B9F0(Param *);
void func_001AE570(Param *);
void func_0012F530(Param *);
void func_0012F6D0(Param *);
char *func_00127DB0(void *, int, int, int);
int func_00127C90(int, int);
int func_0016D300(unsigned char);
int func_0016C1F0(Local *);
void func_00121230(Param *);

void func_0016C3A0(Param *a0)
{
    Local loc;
    char *v0;
    unsigned int i;

    loc.x8 = (ActHdr *)(func_00127D30(a0->x0, a0->x24, 0x74414354, a0->x20) - 4);
    switch (loc.x8->x4) {
    case 0x54:
        func_0015D7B0(a0);
        return;
    case 0x55:
        func_0017B9F0(a0);
        return;
    case 0x60:
        func_001AE570(a0);
        return;
    case 0x66:
        func_0012F530(a0);
        return;
    case 0x67:
        func_0012F6D0(a0);
        return;
    }
    if (!D_001F21BF || !(loc.x8->x14 & 0x100)) {
        v0 = func_00127DB0(a0->x0, a0->x24, 0x6152534C, a0->x20);
        loc.x4 = (List8 *)(v0 + 8);
        loc.x4->count = (unsigned int)(*(int *)(v0 + 4) - 0xC) >> 3;
        for (i = 0; i < loc.x4->count; i++) {
            if (loc.x4->items[i].b != 0) {
                loc.x4->items[i].b = func_00127C90(loc.x4->items[i].a, loc.x4->items[i].b);
            }
        }
        loc.x0 = func_0016D300(loc.x8->x4);
        loc.xC = a0;
        a0->x0 = loc.x4;
        a0->x8 = 0;
        a0->x4 = func_0016C1F0(&loc);
    }
    func_00121230(a0);
}
