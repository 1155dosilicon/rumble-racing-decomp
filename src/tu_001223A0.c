typedef struct { int lsn; int size; char p[0x18]; } F;
extern char D_001E7980[];
extern int D_001E9760;
extern int D_001E9764[16];
void func_0011AA40(char *, char *, char *);
void func_001115B8(int);
int func_0010FFC8(F *, char *);
void *func_00120E60(int, int, int);
int func_001107D8(int, int, void *, int *);
int func_001119B8(void);
void func_00111050(int);
void *func_001223A0(char *name, int *out)
{
    F f;
    char buf[0x40];
    void *p;
    int i, size, al;

    func_0011AA40(buf, D_001E7980, name);
    i = 0;
    goto check;
    do {
        func_001115B8(0);
        if (func_0010FFC8(&f, buf) != 0) {
            break;
        }
        i++;
check:  ;
    } while (i <= D_001E9760);
    if (i > D_001E9760) {
        return 0;
    }
    size = f.size;
    al = (size + 0x7FF) & -0x800;
    p = func_00120E60(al, 1, 0x40);
    if (p == 0) {
        return 0;
    }
    if (func_001107D8(f.lsn, al / 0x800, p, D_001E9764) == 0) {
        func_001119B8();
        return p;
    }
    func_00111050(0);
    func_001119B8();
    if (out != 0) {
        *out = size;
    }
    return p;
}
