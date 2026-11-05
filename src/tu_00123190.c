typedef struct { char p[2]; unsigned char x2; char p3[9]; unsigned char xc; char q[0x1f]; } S;
typedef struct { int x0; char x4[0x1c]; } T;
extern S D_001EF390[8];
extern T D_001EF600[2];
char *func_00123190(int i)
{
    S *s = &D_001EF390[i];
    if ((s->xc == 3 || s->xc == 4) && s->x2 != 0) {
        return D_001EF600[i].x4;
    }
    return 0;
}
