typedef struct N { struct N *next; } N;
typedef struct { char p[0x10]; unsigned char done; char q[0xc7]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern N *D_001EFBB0;
extern N *D_001EFBAC;
extern volatile signed char D_001EFBB4, D_001EFBB5, D_001EFBB6, D_001EF9D5;
extern N *D_001EFBC0[32];
extern N *D_001EFCC0[32];
extern int D_001EF650;
void func_001236B0(void);
N *func_00123C50(int a)
{
    N *n, *p;
    N **s;
    E *e = &D_001EF9E0[D_001EF9DC];
    if (e->done == 0) {
        while (D_001EFBB0 != 0) {
            n = D_001EFBB0;
            D_001EFBB0 = n->next;
            n->next = 0;
            D_001EFBC0[D_001EFBB4] = n;
            if (++D_001EFBB4 == D_001EF650) {
                D_001EFBB4 = 0;
            }
        }
        if (D_001EFBC0[D_001EFBB6] != 0 && D_001EF9D5 == 0) {
            func_001236B0();
        }
    }
    if (a != 0) {
        while ((n = *(s = &D_001EFCC0[D_001EFBB5])) != 0) {
            *s = 0;
            if (++D_001EFBB5 == D_001EF650) {
                D_001EFBB5 = 0;
            }
            n->next = 0;
            p = D_001EFBAC;
            if (p == 0) {
                D_001EFBAC = n;
            } else {
                while (p->next != 0) {
                    p = p->next;
                }
                p->next = n;
            }
        }
    }
    return D_001EFBAC;
}
