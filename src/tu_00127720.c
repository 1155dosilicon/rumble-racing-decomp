typedef struct { char p[0x1a]; short x1a; char q[0x10]; int *x2c; } C;
typedef struct { int x0; C *x4; } B;
typedef struct { char p[0xc0]; unsigned short xc0; } A;
extern int *D_001F0188;
void func_00127720(A *a)
{
    B **q;
    C *c;
    int i;
    int *p = D_001F0188;
    int id = a->xc0;
    q = (B **)(p + 1);
    for (i = p[0]; i > 0; i--) {
        c = (*q++)->x4;
        if (*c->x2c == id) c->x1a--;
    }

}
