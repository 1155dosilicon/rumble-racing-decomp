typedef struct { char p[0x20]; unsigned char x20; char q[3]; } S;
extern S D_001EEFB0[4];
extern char D_001E7980[];
extern int D_001E9760;
void func_0011AA40(char *, char *, char *);
void func_001115B8(int);
int func_0010FFC8(S *, char *);
static int func_00122160(void)
{
    int i;
    S *s = D_001EEFB0;
    for (i = 0; i < 4; i++, s++) {
        if (s->x20 == 0) {
            return i;
        }
    }
    return -1;
}
int func_001221A0(char *name)
{
    char buf[0x40];
    int i;
    int slot = func_00122160();
    if (slot < 0) {
        return -2;
    }
    func_0011AA40(buf, D_001E7980, name);
    i = 0;
    goto check;
    do {
        func_001115B8(0);
        if (func_0010FFC8(&D_001EEFB0[slot], buf) != 0) {
            D_001EEFB0[slot].x20 = 1;
            break;
        }
        i++;

check:  ;
    } while (i <= D_001E9760);
    return i <= D_001E9760 ? slot : -1;
}
