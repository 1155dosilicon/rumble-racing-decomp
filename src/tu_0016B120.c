typedef struct {
    char pad0[0x818];
    int x818;
    char pad1[0x4B0];
    int xCCC;
    char pad2[0x4CC];
} Item;

typedef struct {
    int x0;
    int x4;
    Item items[2];
    int count;
} Mgr;

extern Mgr *D_001EB0A8;

void func_0016B120(void)
{
    int i;
    for (i = 0; i < D_001EB0A8->count; i++) {
        Item *p = &D_001EB0A8->items[i];
        p->x818 = 0;
        p->xCCC = 0;
    }
}
