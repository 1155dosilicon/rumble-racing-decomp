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

void func_001C0EE0(void)
{
    O *s = D_001ED950;
    if (has_work(s)) {
        s->x2C->x1.hi = 1;
    }
}

void func_001C0F30(int *p)
{
    p[1] = 1;
    p[2] = 0;
    p[3] = 1;
    p[4] = 0;
    p[5] = 1;
    p[6] = 0;
}

void func_001C0F50(void)
{
}
