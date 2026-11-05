typedef struct Obj {
    char pad[0xAC];
    void (*fn)(int, struct Obj *, int, int);
} Obj;

typedef struct {
    int x0;
    unsigned char x4;
    char pad[3];
} Elem8;

typedef struct {
    Elem8 elems[0x101];
    int x808;
    int count;
    int x810;
    int obj_count;
    Obj *objs[1];
} Sub;

typedef struct {
    char *x0;
    Sub x4;
} Item;

typedef struct {
    void *x0;
    Item *cur;
} Mgr;

extern Mgr *D_001EB0A8;

void func_001AEB40(int);
void func_001AEB90(char *);

void func_0016B3F0(void)
{
    int i;
    Item *s1 = D_001EB0A8->cur;
    Elem8 *e;
    int n;

    for (i = 0; i < s1->x4.obj_count; i++) {
        Obj *o = s1->x4.objs[i];
        o->fn(3, o, 0, 0);
    }
    n = s1->x4.count;
    e = s1->x4.elems;
    for (i = 0; i < n; i++, e++) {
        if (e->x4 & 1) {
            func_001AEB40(i);
        }
    }
    func_001AEB90(s1->x0 + 0x2F0);
}
