typedef struct N { struct N *next; int x4, x8, xc; char p[0x6030]; } N;
extern volatile signed char D_001EF9D5, D_001EFBB5, D_001EFBB6, D_001EFBB4, D_001EFBB7, D_001EF9D4;
typedef struct { unsigned char a, b, c, d; } X;
extern X D_001EF9B0;
extern unsigned char D_001EF9C4, D_001EF9BC, D_001EF774, D_001EF768, D_001F21BE;
extern int D_001EF650, D_001EF9B4, D_001EF648, D_001EF9D0, D_001EF9CC, D_001EFBB8, D_001EF9B8, D_001EF9C0;
extern int D_001EFB98, D_001EFBAC, D_001EFBA8, D_001EFBA0, D_001EFB94;
extern N *D_001EFB90, *D_001EFBB0;
extern int D_001EF994, D_001EF990, D_001EF884, D_001EF880, D_001EF76C, D_001EF764, D_001EF760, D_001EF9D8;
extern int D_001EFCC0[32], D_001EFBC0[32], D_001EF890[64], D_001EF780[64], D_001EF660[64];
void func_001237B0(int, int);
void func_00122150(void *);
N *func_00120E60(int, int, int);
int func_00121670(int, int, int);
int func_00125F30(char *, unsigned char);
void func_001260B0(char *name, int cnt)
{
    int i;
    N *p, *prev;
    D_001EF650 = cnt;
    D_001EF9B4 = 0;
    D_001EF648 = 0;
    D_001EF9D0 = 0;
    D_001EF9CC = 0;
    func_00122150(func_001237B0);
    D_001EF9B0.a = 0;
    D_001EF9B0.b = 0;
    D_001EF9B0.c = 0;
    D_001EF9B0.d = 0xFF;
    D_001EF9D5 = 0;
    D_001EFBB8 = 0;
    D_001EFBB7 = 0;
    D_001EF9C4 = 0;
    D_001EF9BC = 0;
    D_001EF9B8 = 0;
    D_001EF9D4 = 0;
    D_001EFBB5 = 0;
    D_001EFBB6 = 0;
    D_001EFBB4 = 0;
    D_001EF9C0 = -1;
    for (i = 0; i < D_001EF650; i++) {
        D_001EFCC0[i] = 0;
        D_001EFBC0[i] = 0;
    }
    D_001EFB98 = 0;
    D_001EFB90 = func_00120E60(D_001EF650 * 0x6040, 2, 0x40);
    p = D_001EFB90;
    prev = 0;
    i = D_001EF650;
    do {
        p->next = prev;
        p->x8 = 0;
        p->xc = 0;
        prev = p;
        i--;
        p++;
    } while (i != 0);
    D_001EFBB0 = prev;
    D_001EFBAC = 0;
    D_001EFBA8 = 0;
    D_001EFBA0 = 0;
    D_001EFB94 = 0;
    D_001EFB98 = func_00121670(0x200, 8, 1);
    for (i = 0; i < 0x40; i++) {
        D_001EF890[i] = 0;
    }
    D_001EF994 = 0;
    D_001EF990 = 0;
    for (i = 0; i < 0x40; i++) {
        D_001EF780[i] = 0;
    }
    D_001EF884 = 0;
    D_001EF880 = 0;
    D_001EF774 = 0;
    D_001EF76C = 0;
    for (i = 0; i < 0x40; i++) {
        D_001EF660[i] = 0;
    }
    D_001EF764 = 0;
    D_001EF760 = 0;
    D_001EF768 = 0;
    D_001EF9D8 = 0;
    for (i = 0; i < 4; i++) {
        if (func_00125F30(name, D_001F21BE == 0) >= 0) {
            break;
        }
    }
}
