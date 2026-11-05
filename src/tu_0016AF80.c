typedef struct {
    int x0;
    char x4[0x1198];
} Item;

typedef struct {
    int x0;
    int x4;
    Item items[2];
    int count;
} Mgr;

extern Mgr *D_001EB0A8;

void func_0016F190(char *);

void func_0016AF80(void)
{
    int i;
    for (i = 0; i < D_001EB0A8->count; i++) {
        func_0016F190(D_001EB0A8->items[i].x4);
    }
}
