typedef struct {
    unsigned a : 1, b : 1;
} C;

typedef struct V {
    void (*f0)(void);
    void (*f4)(void *);
    void (*f8)(void);
    void (*fC)(void *);
} V;

typedef struct {
    int x0;
    int *x4;
    int *x8;
    V *v;
    unsigned char x10;
    char pad11[3];
    int x14;
    int x18;
    unsigned char x1C;
    unsigned char x1D;
    char pad1E[2];
    int x20;
    int x24;
} O;

extern O *D_001ED950;

int func_0012C750(int);
void func_0012C770(int);
void func_00109620(int);

inline unsigned char has_work(O *s1)
{
    return s1->x14 != 0 || s1->x18 != 0;
}

inline void emit_tag(O *s1, int tag)
{
    int *p = s1->x8;
    s1->x8 = p + 4;
    *(__int128 *)p = 0;
    p[3] = tag;
}

inline void wait_dma(O *s1)
{
    if (s1->x1D != 0) {
        while (!(*(volatile int *)0x1000E010 & 0x100))
            ;
        s1->x1D = 0;
    }
}

inline void set_bank(O *s1, int bank)
{
    s1->x0 = bank;
    s1->x4 = (int *)((char *)0x70000000 + (bank << 13));
    s1->x8 = s1->x4;
}

void func_001C0530(void)
{
    int qwc;
    O *s1;
    int dst;

    s1 = D_001ED950;
    if (s1->x10 != 0) {
        s1->v->f8();
    }
    if (has_work(s1)) {
        emit_tag(s1, 0x17000000);
    }
    if (has_work(s1)) {
        qwc = ((int)s1->x8 - (int)s1->x4) / 16;
        if (s1->x20 == 0) {
            dst = func_0012C750(qwc) & 0xCFFFFFFF;
            func_0012C770(qwc);
        } else {
            dst = s1->x20;
            s1->x20 = dst + (qwc << 4);
            s1->x24 -= qwc;
        }
        wait_dma(s1);
        func_00109620(0);
        *(volatile int *)0x1000D020 = qwc;
        *(volatile int *)0x1000D010 = dst;
        *(volatile int *)0x1000D080 = (int)s1->x4;
        ((volatile C *)0x1000E000)->b = 0;
        *(volatile int *)0x1000E010 = 0x100;
        *(volatile int *)0x1000D000 = 0x100;
        s1->x1D = 1;
        set_bank(s1, 1 - s1->x0);
    } else {
        set_bank(s1, s1->x0);
    }
    s1->x1C = 1;
    s1->x14 = 0;
    s1->x18 = 0;
    emit_tag(s1, 0x13000000);
    wait_dma(s1);
}

void func_001C0770(void)
{
    O *p = D_001ED950;
    p->x20 = 0;
    p->x24 = 0;
    p->x1D = 0;
}

void func_001C0790(void)
{
}

void func_001C07A0(void)
{
}
