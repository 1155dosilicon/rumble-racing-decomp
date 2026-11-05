typedef struct { unsigned char x0; char p[0x2b]; } S;
extern S D_001EF390[8];
extern unsigned char D_001EF38C;
void func_0010EA88(int, int);
void func_0010E820(void);
void func_00122960(void)
{
    int i;
    S *p;
    if (D_001EF38C != 0) {
        p = D_001EF390;
        for (i = 0; i < 2; i++, p++) {
            if (p->x0 != 0) {
                func_0010EA88(i, 0);
            }
        }
        func_0010E820();
        D_001EF38C = 0;
    }
}
