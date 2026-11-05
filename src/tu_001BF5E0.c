typedef struct V {
    void (*f0)(void);
    void (*f4)(void *);
    void (*f8)(void);
    void (*fC)(void *);
} V;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    V *v;
    char unk10;
    char pad11[0xF];
    int x20;
    int x24;
} O;

typedef struct {
    char pad[0x40];
    int x40;
    int x44;
    int x48;
    int x4C;
    int x50;
    int x54;
} Arg1BF5E0;

typedef struct {
    int a0;
    int a4;
    int a8;
    int aC;
    int a10;
    int a14;
    int a18;
} Local50;

extern O *D_001ED950;
extern V D_001ED910[];

void func_001C0530(void);

inline int get_buf(O *s1, int *out_size)
{
    if (out_size != 0) {
        *out_size = s1->x24;
    }
    return s1->x20;
}

inline void set_buf(O *s1, int addr, int size)
{
    s1->x20 = addr;
    s1->x24 = size;
}

void func_001BF5E0(Arg1BF5E0 *arg0)
{
    int i;
    int old_x20;
    O *s1;
    Local50 loc;
    int old_x24;

    s1 = D_001ED950;
    old_x20 = get_buf(s1, &old_x24);
    set_buf(s1, arg0->x48, 500);
    func_001C0530();
    s1->unk10 = 2;
    s1->v = D_001ED910;
    s1->v->f0();
    s1->v->fC(&loc);
    loc.a0 = arg0->x54 << 1;
    loc.a4 = arg0->x50 - 1;
    loc.aC = arg0->x50 - 1;
    loc.a14 = arg0->x40;
    loc.a18 = arg0->x44;
    for (i = 0; i < arg0->x50 - 1; i++) {
        loc.a8 = i;
        loc.a10 = i;
        s1->v->f4(&loc);
        func_001C0530();
    }
    arg0->x4C = (s1->x20 - arg0->x48) / 16;
    set_buf(s1, old_x20, old_x24);
}
