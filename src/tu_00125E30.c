typedef struct { int x0; char q[0xd4]; } E;
extern int D_001EF9D8, D_001EF9DC;
extern E D_001EF9E0[2];
extern volatile signed char D_001EF9D5;
extern int D_001EFBAC, D_001EFBA8;
int func_00122270(int);
int func_00125E30(int i)
{
    if (i > D_001EF9D8 || i < 0) {
        return -1;
    }
    if (i < D_001EF9DC) {
        return -1;
    }
    if (D_001EF9D5 != 0) {
        return -1;
    }
    if (D_001EFBAC != 0 && i > 0) {
        return -1;
    }
    if (D_001EFBA8 != 0 && i > 0) {
        return -1;
    }
    if (func_00122270(D_001EF9E0[i].x0) != 0) {
        return -1;
    }
    D_001EF9DC--;
    D_001EF9D8--;
    return i;
}
