typedef struct {
    char pad[0x180];
    void *x180;
    void *x184;
} S;

void func_00134B40(void *);
void func_00121230(void *);

void func_001304B0(S *p)
{
    if (p->x180 != 0) {
        func_00134B40(p->x180);
    }
    if (p->x184 != 0) {
        func_00121230(p->x184);
    }
    func_00121230(p);
}
