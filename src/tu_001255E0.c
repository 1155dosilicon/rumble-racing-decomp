typedef struct { char p[0x30]; short x30, x32; char q[0xa4]; } E;
extern E D_001EF9E0[2];
extern int D_001EF9DC;
void func_001255E0(void)
{
    if (D_001EF9DC >= 0) {
        D_001EF9E0[D_001EF9DC].x30 = 0;
        D_001EF9E0[D_001EF9DC].x32 = 0;
    }
}
