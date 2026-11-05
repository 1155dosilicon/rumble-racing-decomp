typedef struct {
    char d[0x80];
} Elem128;

typedef struct {
    char pad[0x90];
    Elem128 x90;
} S;

extern Elem128 D_001E0420[];
void func_00120330(void *, void *, int);

void func_001300D0(S *p, int idx)
{
    func_00120330(&p->x90, &D_001E0420[idx], 0x80);
}
