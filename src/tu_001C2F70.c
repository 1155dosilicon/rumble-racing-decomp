typedef struct {
    unsigned char a;
    unsigned char b;
    char pad[2];
    int x4;
    int x8;
    int xC;
    int x10;
} Slot;

extern int D_00245410[];
extern int D_00245430[];
extern char D_00245434[];
extern Slot D_00245C88[];
extern int D_001F4B98;

void func_001C3010(void);
int func_00112630(void);
void func_001C4C80(void);
void func_00112DB0(int, int, int *);

int func_001C2F70(void)
{
    int r;
    int i;
    int j;
    Slot *p;

    func_001C3010();
    r = func_00112630();
    if (r == 0) {
        D_00245410[0] = 0;
        D_00245430[0] = 0;
        D_00245434[0] = 0;
        func_001C4C80();
        p = D_00245C88;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 1; j++) {
                p->a = 0;
                p->b = 0;
                p->x10 = 0;
                p->xC = 0;
                p->x4 = i;
                p->x8 = j;
                p++;
            }
        }
        D_001F4B98 = 1;
    }
    return r;
}

void func_001C3010(void)
{
    int s;
    if (D_001F4B98 == 1) {
        if (D_00245410[0] != 0) {
            func_00112DB0(0, 0, &s);
        }
        D_001F4B98 = 0;
    }
}

char func_001C3060(void)
{
    return D_00245434[0];
}
