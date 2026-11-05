typedef struct { char p[0x2c]; } S;
typedef struct { char p[0x20]; } T;
extern S D_001EF390[8];
extern T D_001EF600[2];
extern int D_001EF388, D_001EF640;
void func_00122A00(int, int, T *, S *);
void func_00123090(void)
{
    int i;
    D_001EF388 += 5;
    D_001EF640 += 1;
    for (i = 0; i < 2; i++) {
        func_00122A00(i, 0, &D_001EF600[i], &D_001EF390[i]);
    }

}
