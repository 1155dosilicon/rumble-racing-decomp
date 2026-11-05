typedef struct { char p0[3]; unsigned char x3; int x4; char p8[0x10]; unsigned char x18[3]; unsigned char x1b; char q[0x10]; } P;
extern P D_001EF390[8];
void func_00123200(int, int);
void func_00123290(int, int);
void func_0010F240(int, int, void *);
void func_001233B0(int i)
{
    P *p;
    func_00123200(i, 0);
    func_00123290(i, 0);
    p = &D_001EF390[i];
    if (p->x3 != 0) {
        func_0010F240(i, 0, p->x18);
        p->x3 = 0;
    }
}
