typedef struct {
    char pad[0x40];
    void *p40;
    void *p44;
    void *p48;
} Struct1BFE10;

void func_00121230(void *);

void func_001BFE10(Struct1BFE10 *p)
{
    func_00121230(p->p48);
    func_00121230(p->p44);
    func_00121230(p->p40);
    func_00121230(p);
}

void func_001BFE50(void *p)
{
}
