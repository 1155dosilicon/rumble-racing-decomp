typedef struct {
    char pad[0x158];
    char *x158;
} A;

typedef struct {
    char pad0[0x34];
    char x34;
    char pad35[0x9D3];
    A *xA08;
} B;

typedef struct {
    char pad[0x780];
    B *p[8];
} G;

typedef struct {
    float a;
    int b;
    int c;
} T;

extern G *D_001F28FC;
extern T D_001F4BB0[4];

void func_001C67A0(int);
void func_001AB7B0(int);

void func_001C6750(int i)
{
    *D_001F28FC->p[i]->xA08->x158 = i;
    func_001C67A0(i);
    func_001AB7B0(i);
}

void func_001C67A0(int i)
{
    D_001F28FC->p[i]->x34 = 0;
    D_001F4BB0[i].a = 2.0f;
    D_001F4BB0[i].b = 1;
    D_001F4BB0[i].c = 0;
}
