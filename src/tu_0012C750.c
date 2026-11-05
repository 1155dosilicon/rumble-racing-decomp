typedef struct { char p[0x2b110]; int f; char q[0x3c]; } S;
typedef struct { S *x0; int x4; S *x8; int xc, x10, x14; int x18, x1c, x20; char x24; float x28; } G;
extern G *D_001E9AB4; extern int D_001F08BC;
void func_00121230(void *); void func_00109EF8(int); void func_001090D0(int, int); void func_0012C3F0(void); void func_0012C1B0(int); void func_0012C600(void); void func_0012BBD0(void); void func_0012C160(void);
int func_0012C640(int); void func_0012C290(int, int); void func_0012C470(S *); void func_00100AB0(int, int); int func_00164360(void); void func_0012C860(int, int);
int func_0012C750(void) { G *e = D_001E9AB4; return (e->x1c + e->x20 * 16) | 0x30000000; }
void func_0012C770(int n) { if (n) { func_0012C290(D_001E9AB4->x1c + D_001E9AB4->x20 * 16, n); D_001E9AB4->x20 += n; } }
