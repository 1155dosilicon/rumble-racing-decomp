typedef struct { unsigned char x0, x1, x2, x3; int x4, x8; unsigned char xc, xd; char pe[0x1c]; unsigned char x2a; char q; } P;
typedef struct { char p[0x100]; } T;
extern P D_001EF390[8];
extern T D_001EF400[2];
extern unsigned char D_001EF38C, D_001EF38D, D_001EF38E;
extern int D_001EF640;
int func_0010E640(int);
int func_0010E8A0(int, int, T *);
void func_00122960(void);
int func_00122860(int a)
{
    int i;
    int err;
    P *p;
    T *t;
    D_001EF38E = a;
    D_001EF38D = 0;
    if (func_0010E640(0) != 1) {
        return -3;
    }
    D_001EF38C = 1;
    p = D_001EF390;
    for (i = 0; i < 2; i++, p++) {
        p->x0 = 0;
        p->x4 = 1;
        p->xc = 0;
        p->xd = 0;
        p->x8 = 0;
        p->x2a = 0;
        p->x1 = 0;
        p->x2 = 0;
        p->x3 = 0;
    }
    err = -4;
    t = D_001EF400;
    p = D_001EF390;
    for (i = 0; i < 2; i++, t++, p++, err--) {
        if (func_0010E8A0(i, 0, t) != 1) {
            func_00122960();
            return err;
        }
        p->x0 = 1;
    }

    D_001EF640 = 0;
    return 0;
}
