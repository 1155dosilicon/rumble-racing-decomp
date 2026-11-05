typedef struct {
    unsigned char a;
    unsigned char b;
    char pad[2];
    int x4;
    int x8;
    int xC;
    int x10;
} Slot;

typedef struct {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
    int x14;
    int x18;
    unsigned char x1C;
    char pad1D[3];
    int x20;
    unsigned char x24;
    unsigned char x25;
    char pad26[2];
    unsigned char x28;
    char pad29[3];
    int x2C;
    int x30;
    int x34;
    int x38;
    int x3C;
    int *x40;
    char name[0x800];
    int x844;
    int x848;
    int x84C;
    int x850;
    char pad854[0x10];
    int x864;
    int x868;
    int pad86C;
    int *x870;
    int pad874;
    Slot slots[2][1];
} S;

extern S D_00245410[];
extern int D_001F4B98;

int func_00112EF0(int, int, int *, int *, int *);
void func_001C3070(void);
unsigned int func_0011B058(char *);
void func_0011AF44(char *, char *);
static int func_001C3FB0(void);

int func_001C3E30(int i, int j)
{
    Slot *p = &D_00245410->slots[i][j];
    if (func_00112EF0(i, j, &D_00245410->x10, &D_00245410->x14, &D_00245410->x18) == 0) {
        D_00245410->x0 = 1;
        D_00245410->x4 = i;
        D_00245410->x8 = j;
        D_00245410->x1C = 1;
        p->a = 1;
        return 1;
    }
    return 0;
}

int func_001C3EF0(int i, int j)
{
    int r = func_001C3FB0();
    if ((unsigned char)r == 0) {
        if (i < 0 || i >= 2) {
            return 2;
        }
        if (j < 0 || j >= 1) {
            return 3;
        }
        if (D_00245410->slots[i][j].b == 0) {
            return 4;
        }
        r = 0;
    }
    return r;
}

static int func_001C3FB0(void)
{
    if (D_001F4B98 == 1) {
        if (D_00245410->x24 == 1) {
            return 5;
        }
        if (D_00245410->x24 == 2) {
            return 6;
        }
        return 0;
    }
    return 1;
}

int func_001C4000(int a, int b)
{
    int r = func_001C3EF0(a, b);
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 0xE;
        D_00245410->x2C = a;
        D_00245410->x30 = b;
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C40A0(int a, int b, char *name, int d, int e)
{
    int r = func_001C3EF0(a, b);
    if ((unsigned char)r == 0) {
        if (func_0011B058(name) > 0x3FF) {
            r = 7;
        }
    }
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 2;
        D_00245410->x2C = a;
        D_00245410->x30 = b;
        func_0011AF44(D_00245410->name, name);
        D_00245410->x84C = d;
        D_00245410->x850 = e;
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C41A0(int a)
{
    int r = func_001C3FB0();
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 3;
        D_00245410->x34 = a;
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C4220(int a, int b, int c, int *d)
{
    int r = func_001C3FB0();
    if ((unsigned char)r == 0) {
        if (b % 64 != 0) {
            r = 0x15;
        }
    }
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 5;
        D_00245410->x34 = a;
        D_00245410->x38 = b;
        D_00245410->x3C = c;
        D_00245410->x40 = d;
        if (d != 0) {
            *d = 0;
        }
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C42F0(int a, int b, int c, int *d, int e)
{
    int r = func_001C3FB0();
    if ((unsigned char)r == 0) {
        if (b % 64 != 0) {
            r = 0x15;
        }
    }
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 6;
        D_00245410->x34 = a;
        D_00245410->x38 = b;
        D_00245410->x3C = c;
        D_00245410->x864 = e;
        D_00245410->x40 = d;
        if (d != 0) {
            *d = 0;
        }
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C43C0(int a)
{
    int r = func_001C3FB0();
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 7;
        D_00245410->x34 = a;
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C4440(int a, int b, char *name)
{
    int r = func_001C3EF0(a, b);
    if ((unsigned char)r == 0) {
        if (func_0011B058(name) > 0x3FF) {
            r = 7;
        }
    }
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 0xD;
        D_00245410->x2C = a;
        D_00245410->x30 = b;
        func_0011AF44(D_00245410->name, name);
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C4520(int a, int b, char *name)
{
    int r = func_001C3EF0(a, b);
    if ((unsigned char)r == 0) {
        if (func_0011B058(name) > 0x3FF) {
            r = 7;
        }
    }
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 8;
        D_00245410->x2C = a;
        D_00245410->x30 = b;
        func_0011AF44(D_00245410->name, name);
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C4600(int a, int b, char *name, int d)
{
    int r = func_001C3EF0(a, b);
    if ((unsigned char)r == 0) {
        if (func_0011B058(name) > 0x3FF) {
            r = 7;
        }
    }
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 9;
        D_00245410->x2C = a;
        D_00245410->x30 = b;
        func_0011AF44(D_00245410->name, name);
        D_00245410->x868 = d;
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}

int func_001C46F0(int a, int b, char *name, unsigned char d, int e, int f, int *g)
{
    int r = func_001C3EF0(a, b);
    if ((unsigned char)r == 0) {
        if (func_0011B058(name) > 0x3FF) {
            r = 7;
        }
    }
    if ((unsigned char)r == 0) {
        D_00245410->x24 = 1;
        D_00245410->x28 = 0xA;
        D_00245410->x2C = a;
        D_00245410->x30 = b;
        func_0011AF44(D_00245410->name, name);
        D_00245410->x848 = f;
        D_00245410->x844 = e;
        D_00245410->x84C = d;
        D_00245410->x870 = g;
        if (g != 0) {
            *g = 0;
        }
        func_001C3070();
    } else {
        D_00245410->x24 = 3;
        D_00245410->x25 = r;
    }
    return r;
}
