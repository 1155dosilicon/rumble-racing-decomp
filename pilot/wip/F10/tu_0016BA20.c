typedef struct {
    char pad[0x10];
    int arr[4];
} Sub70;

typedef struct {
    char pad0[0x30];
    char x30[0x40];
    Sub70 *x70;
    int x74;
    unsigned int x78;
    int x7C;
    float x80;
    float x84;
    char x88;
} Obj;

typedef struct {
    char *x0;
    char pad0[0xCC8];
    int count;
    int xCD0;
    Obj *arr[0x12C];
    float f1184[3];
    float f1190;
} Item;

typedef struct {
    void *x0;
    Item *cur;
} Mgr;

extern Mgr *D_001EB0A8;

float func_00155B10(char *, char *);

void func_0016BA20(Obj *a0, int a1)
{
    Item *s0 = D_001EB0A8->cur;
    if (s0->count == 300) {
        return;
    }
    if (!(a0->x78 & 4)) {
        a1 = 0;
    } else if (a1 < 0) {
        float tmp = a0->x80;
        float f1 = tmp * func_00155B10(s0->x0, a0->x30);
        float *p = s0->f1184;
        if (f1 < s0->f1184[1]) {
            a1 = 1;
            if (f1 < p[0]) {
                if (f1 < 0.0f) {
                    a0->x84 = 0.0f;
                } else {
                    a0->x84 = f1 * p[3];
                }
                a1 = 0;
            }
        } else {
            a1 = 3;
            if (f1 < p[2]) {
                a1 = 2;
            }
        }
    }
    a0->x88 = a1;
    if (a0->x70->arr[a1] != 0) {
        s0->arr[s0->count] = a0;
        s0->count++;
    }
}
