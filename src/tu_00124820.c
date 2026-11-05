extern void *D_001EF9A0[4];
typedef struct { unsigned char a, b, c, d; } X;
extern X D_001EF9B0;
void func_00125090(void *);
void func_00124820(void)
{
    unsigned int i;
    for (i = 0; i < D_001EF9B0.a; i++) {
        func_00125090(D_001EF9A0[i]);
    }
    D_001EF9B0.a = 0;
    for (i = 0; i < D_001EF9B0.b; i++) {
        func_00125090(D_001EF9A0[i + 2]);
    }
    D_001EF9B0.b = 0;
    D_001EF9B0.c = 0;
    D_001EF9B0.d = 0xFF;

}
