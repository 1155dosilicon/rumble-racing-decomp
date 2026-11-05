typedef struct { int x; } N;
extern char D_001F0260[8];
void func_0012AAF0(void *, int);
void func_00121230(void *);
void func_001A86A0(N *p)
{
    if (p) {
        func_0012AAF0(D_001F0260, p->x);
        func_00121230(p);
    }
}
