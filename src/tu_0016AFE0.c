typedef struct {
    char pad0[0xCD0];
    int xCD0;
    char pad1[0x4C8];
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

void func_0016B110(int);
void func_0016AF10(void);
void func_0016B0F0(int);

void func_0016AFE0(int a0, int a1, int a2)
{
    int i;
    func_0016B110(a0);
    D_001EB0A8->x2344 = a1;
    D_001EB0A8->x2348 = a2;
    for (i = 0; i < D_001EB0A8->count; i++) {
        D_001EB0A8->items[i].xCD0 = a2;
        a2 += a1;
    }
    func_0016AF10();
    func_0016B0F0(0);
}
