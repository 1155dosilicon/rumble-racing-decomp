typedef struct { char pad[0xaac]; char buf[0x30]; signed char n; } S;
void func_00137460(S *p, char c) { if (p->n < 48) { p->buf[p->n++] = c; } }
