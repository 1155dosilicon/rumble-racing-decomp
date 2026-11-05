typedef struct {
    int x0;
    unsigned char x4;
    char pad[3];
} Elem8;

typedef struct {
    Elem8 elems[0x101];
    int x808;
    int count;
    char pad[0x980];
} Sub;

typedef struct {
    char *x0;
    Sub x4;
    int x1194;
    float x1198;
} Item;

typedef struct {
    void *x0;
    int x4;
    Item items[2];
    int count;
} Mgr;

extern Mgr *D_001EB0A8;

void func_00154E30(char *, int);
void func_0016F270(Sub *);
unsigned char *func_00160D70(unsigned char);
void func_0016F2A0(Sub *, char *, float, void *);

void func_0016B950(void)
{
    int i;
    for (i = 0; i < D_001EB0A8->count; i++) {
        Item *s1 = &D_001EB0A8->items[i];
        unsigned char *v0;
        Elem8 *e;
        int j;
        func_00154E30(s1->x0, 0);
        func_0016F270(&s1->x4);
        v0 = func_00160D70(*(unsigned char *)(*(int *)(s1->x0 + 0x5BC) + 0xA));
        e = s1->x4.elems;
        for (j = 0; j < s1->x4.count; j++) {
            e->x4 = *v0;
            e++;
            v0++;
        }
        func_0016F2A0(&s1->x4, s1->x0, s1->x1198, D_001EB0A8->x0);
    }
}
