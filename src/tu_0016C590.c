extern int D_001F21D4;

int func_00127B50(int *);
void *func_00127C90(int, int);
void func_00127BA0(void *);
void func_00127B10(int *);

void func_0016C590(int *a0)
{
    if (func_00127B50(a0) != 0) {
        func_00127BA0(func_00127C90(a0[7], a0[8]));
    }
    func_00127B10(a0);
    D_001F21D4 = a0[0];
}
