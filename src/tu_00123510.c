typedef struct { char p[0x10]; unsigned char done; char q[0xc7]; } E;
extern E D_001EF9E0[2];
extern int D_001EF9DC;
int func_00123510(void) { return D_001EF9E0[D_001EF9DC].done; }
