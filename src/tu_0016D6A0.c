extern int D_001F25FC;
extern void *D_001F2600;

void *func_00120E60(int, int, int);
void func_0016D6E0(void);

void func_0016D6A0(unsigned int a0)
{
    D_001F25FC = (a0 >> 2) + 1;
    D_001F2600 = func_00120E60(D_001F25FC * 4, 2, 0x10);
    func_0016D6E0();
}
