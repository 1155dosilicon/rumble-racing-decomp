typedef struct {
    int x0;
    unsigned int end;
} Pool;

extern Pool *D_001F2460;
extern Pool *D_001F245C;

void func_00121760(Pool *, void *);
void func_00121230(void *);

void func_0016BBE0(void *a0)
{
    if ((unsigned int)a0 > (unsigned int)D_001F2460 && (unsigned int)a0 < D_001F2460->end) {
        func_00121760(D_001F2460, a0);
    } else if ((unsigned int)a0 > (unsigned int)D_001F245C && (unsigned int)a0 < D_001F245C->end) {
        func_00121760(D_001F245C, a0);
    } else {
        func_00121230(a0);
    }
}
