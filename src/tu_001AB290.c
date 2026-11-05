typedef struct N { struct N *next; unsigned int flags; } N;
extern N *D_001F31B8;
void func_001AA730(N *);
void func_001AB290(void)
{
    N *next;
    N *prev = 0;
    N *p = D_001F31B8;
    while (p) {
        next = p->next;
        if (p->flags & 0x80000000) {
            if (prev) prev->next = next;
            else D_001F31B8 = next;
            func_001AA730(p);
        } else {
            prev = p;
        }
        p = next;
    }
}
