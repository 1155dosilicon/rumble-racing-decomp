typedef struct N { struct N *next; unsigned int flags; } N;
extern N *D_001F31B4;
void func_001A8B70(N *);
void func_001A9CC0(void)
{
    N *next;
    N *prev = 0;
    N *p = D_001F31B4;
    while (p) {
        next = p->next;
        if (p->flags & 0x80000000) {
            if (prev) prev->next = next;
            else D_001F31B4 = next;
            func_001A8B70(p);
        } else {
            prev = p;
        }
        p = next;
    }
}
