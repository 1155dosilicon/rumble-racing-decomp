typedef struct N { struct N *next; int x4; } N;
typedef struct { char p[0x18]; short x18, x1a; char q[0xb8]; unsigned char xd4; char r[3]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern void *D_001EFBAC;
extern int D_001EF9B8;
extern unsigned char D_001EF9C4, D_001F21BE;
extern N *D_001EFB94;
extern void *D_001EFB98;
void func_001242A0(void);
void func_001262C0(int);
void func_00123610(void);
void func_00123540(void);
void func_00121760(void *, N *);
int func_001248C0(int a)
{
    E *e;
    N *n;
    int r;
    if (a != 0) {
        func_001242A0();
    }
    e = &D_001EF9E0[D_001EF9DC];
    if (D_001EFBAC == 0) {
        if (e->xd4 == 2) {
            D_001EF9B8 = 0;
            e->xd4 = 4;
            if (D_001EF9C4 & 0x40) {
                D_001EF9C4 &= 0xBF;
                if (D_001F21BE != 0) {
                    func_001262C0(1);
                }
            }
        } else if (e->xd4 == 3) {
            D_001EF9B8 = 0;
            D_001EF9C4 &= 0xBF;
            func_00123610();
            e->xd4 = 5;
            e->x18 = 0x200;
            e->x1a = -1;
        } else if (e->xd4 == 6) {
            e->x1a = -2;
            D_001EF9B8 = 0;
            D_001EF9C4 &= 0xBF;
            func_00123540();
            e->xd4 = 7;
        }
    }
    n = D_001EFB94;
    if (n == 0) {
        return 0;
    }
    r = n->x4;
    D_001EFB94 = n->next;
    func_00121760(D_001EFB98, n);
    return r;
}
