typedef struct {
    char data[0xA0];
    int xA0;
    char pad[0x5C];
} SubItem;

typedef struct {
    char pad[0x1980];
    SubItem items[2];
} Mgr;

extern Mgr *D_001ED120;
extern void func_00100FB0(void *, short, int, int, int, int, int, int);
extern void func_00109620(int);
extern void func_00101270(void *, void *);
extern void func_00100AB0(int, int);

void func_001BCF10(int idx) {
    char buf[0x70];
    SubItem *sub = &D_001ED120->items[idx];
    func_00100FB0(buf, sub->xA0, 1, 0x30, 0x20, 0x10, 8, 5);
    func_00109620(0);
    func_00101270(buf, sub);
    func_00100AB0(0, 0);
}
