typedef struct { char p[0x20]; unsigned char x20; char q[3]; } S;
extern S D_001EEFB0[4];
extern void *D_001EEFA8;
extern int D_001EEFA4, D_001EF044;
int func_001112D0(int);
void func_00111C10(int);
void func_0010CEF8(void);
void *func_001201F0(int, int);
void func_0010FAE0(int, void *, int);
int func_00109290(void);
void func_00109230(int, int);
void func_0010F928(void *);
void func_001220E0(unsigned char);
void func_001115B8(int);
void func_00111868(void);
int func_001224D0(void)
{
    int i;
    D_001EEFA4 = 0;
    D_001EF044 = 0;
    for (i = 0; i < 4; i++) {
        D_001EEFB0[i].x20 = 0;
    }
    if (func_001112D0(0) == 0) {
        return -1;
    }
    func_00111C10(1);
    func_0010CEF8();
    D_001EEFA8 = func_001201F0(0x2000, 0x10);
    func_0010FAE0(0, D_001EEFA8, 0x2000);
    func_00109230(func_00109290(), 1);
    func_0010F928(func_001220E0);
    func_001115B8(0);
    func_00111868();
    return 0;
}
