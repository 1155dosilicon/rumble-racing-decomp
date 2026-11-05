typedef struct {
    char data[0xA0];
    int xA0;
    int xA4;
    int xA8;
    int xAC;
    int xB0;
    float fB4;
    float fB8;
    float fBC[2];
    char xC4;
    char pad[0x3B];
} SubItem;

typedef struct {
    float v0[4];
    float v10[4];
    char pad[0x1900];
    void *p1920;
    void *p1924;
    void *p1928;
    unsigned char x192C;
    char pad2[3];
    float f1930;
    float f1934;
    float f1938[3];
    float f1944;
    int x1948;
    int count194C;
    char pad3[0x30];
    SubItem items[2];
    unsigned char active1B80;
} Mgr;

extern Mgr *D_001ED120;
extern int D_001F0260;

extern void func_0012AAF0(void *, int);
extern void func_001BCF10(int);
extern void func_001C8740(void *, void *);
extern void func_001CB1B0(void);
extern void func_001BBD60(void);

void func_001BD1B0(void) {
    int i;
    for (i = 0; i < D_001ED120->count194C; i++) {
        func_0012AAF0(&D_001F0260, D_001ED120->items[i].xA0);
    }
}

void func_001BD210(void) {
    int i;
    if (!D_001ED120->active1B80) {
        return;
    }
    for (i = 0; i < D_001ED120->count194C; i++) {
        func_001BCF10(i);
    }
}

void func_001BD270(void) {
    Mgr *m = D_001ED120;
    unsigned char c;
    if (!m->active1B80) {
        return;
    }
    c = m->x192C;
    if (c == 4 || c == 3) {
        if (c == 3) {
            func_001C8740(m, m->v10);
        }
        func_001CB1B0();
    } else {
        func_001BBD60();
    }
}
