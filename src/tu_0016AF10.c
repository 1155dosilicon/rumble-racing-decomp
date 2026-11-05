typedef struct {
    int x0;
    char x4[0x1190];
    int x1194;
    int x1198;
} Item;

typedef struct {
    int x0;
    int x4;
    Item items[2];
    int count;
    int x2344;
    int x2348;
} Mgr;

extern Mgr *D_001EB0A8;

void func_0016F010(char *);

void func_0016AF10(void)
{
    int i;
    for (i = 0; i < D_001EB0A8->count; i++) {
        Item *p = &D_001EB0A8->items[i];
        p->x1194 = i;
        p->x0 = 0;
        p->x1198 = 0;
        func_0016F010(p->x4);
    }
}
