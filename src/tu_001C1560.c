typedef struct {
    unsigned char lo : 7;
    unsigned char hi : 1;
} Bits;

typedef struct {
    char pad0;
    Bits x1;
} C;

typedef struct {
    char pad[0x14];
    int x14;
    int x18;
    char pad1C[0x10];
    C *x2C;
} O;

extern O *D_001ED950;

inline unsigned char has_work(O *s1)
{
    return s1->x14 != 0 || s1->x18 != 0;
}

void func_001C1560(void)
{
    O *s = D_001ED950;
    if (has_work(s)) {
        s->x2C->x1.hi = 1;
    }
}

void func_001C15B0(int *p)
{
    p[1] = 1;
    p[2] = 0;
    p[3] = 1;
    p[4] = 0;
}

void func_001C15D0(void)
{
}
