typedef struct {
    char pad[0x104];
    void *x104;
} S;

void func_001CD6D0(void *);

void func_00135D90(S *s)
{
    if (s->x104 != 0) {
        func_001CD6D0(s->x104);
        s->x104 = 0;
    }
}
