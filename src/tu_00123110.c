typedef struct { char p[2]; unsigned char x2; char q[0x29]; } S;
typedef struct { short x0; unsigned short x2; char p[0x1c]; } T;
extern S D_001EF390[8];
extern T D_001EF600[2];
int func_00123110(int i)
{
    if (D_001EF390[i].x2 != 0) {
        T *t = &D_001EF600[i];
        return t->x2;
    }

    return 0;
}
