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

void func_0016F260(char *, int);

void func_0016B080(int a0)
{
    int i;
    for (i = 0; i < D_001EB0A8->count; i++) {
        func_0016F260(D_001EB0A8->items[i].x4, a0);
    }
}
