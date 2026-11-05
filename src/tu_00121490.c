extern int *D_001F21C0;
extern int D_001F21CC, D_001F21C8, D_001F21C4;
extern char D_001F21BE;
extern char D_00228640[];
extern char D_001E7978[];
extern long long D_001F29B0;
int func_001201F0(int, int);
void func_001C86F0(void);
void func_00163F80(void);
void func_00120B10(void);
void func_001A7770(void);
int func_001224D0(void);
void func_001AB4A0(void);
int func_00122860(int);
void func_001C2F70(void);
int func_00122690(void);
void func_00121490(void)
{
    int i;
    D_001F21C0 = (int *)func_001201F0(0x54, 0x10);
    for (i = 0; i < 0x11; i++) {
        D_001F21C0[i] = 0;
    }
    D_001F21CC = func_001201F0(0x190, 0x10);
    D_001F21C8 = func_001201F0(0x80, 0x10);
    D_001F21C4 = func_001201F0(0x80, 0x10);
    D_001F21BE = 1;
    D_00228640[0] = 0;
    D_001F29B0 = *(long long *)D_001E7978;

    func_001C86F0();
    func_00163F80();
    func_00120B10();
    func_001A7770();
    func_001224D0();
    func_001AB4A0();
    func_00122860(1);
    func_001C2F70();
    func_00122690();
}
