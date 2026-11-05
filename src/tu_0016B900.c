typedef struct {
    char pad0[0x810];
    int x810;
    char pad1[0x988];
} Item;

typedef struct {
    void *x0;
    int x4;
    Item items[2];
    int count;
} Mgr;

extern Mgr *D_001EB0A8;

void func_0016B900(char *a0)
{
    int i;
    D_001EB0A8->x0 = a0;
    for (i = 0; i < D_001EB0A8->count; i++) {
        D_001EB0A8->items[i].x810 = **(short **)(*(int *)(a0 + 0xC) + 0x10);
    }
}
