typedef struct {
    char pad[0xA];
    unsigned char xA;
} Sub110;

typedef struct {
    int x0;
    int x4;
    int x8;
    int xc;
    char pad0[0xC4];
    float xD4;
    float xD8;
    int xDC;
    float xE0[4];
    char pad1[0x20];
    Sub110 *x110;
} Obj;

typedef struct {
    char pad[0x180];
    float m[16];
} Cam0;

typedef struct {
    unsigned char flags;
    char pad[7];
} CamSub;

typedef struct {
    Cam0 *c0;
    int x4;
    CamSub arr[1];
} Cam;

typedef struct Node {
    struct Node *next;
    Obj *obj;
    char pad[0x20];
    int x28;
} Node;

typedef struct {
    Obj *obj;
    float dist;
} SortItem;

typedef struct {
    SortItem items[500];
    SortItem *ptrs[500];
    int count;
} SortList;

extern Node *D_001F0F10;
unsigned char func_0012D0C0(float *, Cam0 *, int, float);

inline unsigned char vis_check(Obj *obj, Cam *cam, float *out_dist)
{
    float v[4];
    Cam0 *c0 = cam->c0;
    float *m;
    float *r;
    float *p;
    if (obj->x110 != 0 && !(cam->arr[obj->x110->xA].flags & 2)) {
        return 0;
    }
    m = c0->m;
    asm {
        lqc2 vf1, 0x0(m)
        lqc2 vf2, 0x10(m)
        lqc2 vf3, 0x20(m)
        lqc2 vf4, 0x30(m)
    }
    p = obj->xE0;
    asm { .set reorder }
    r = v;
    asm {
        .set noreorder
        lqc2 vf9, 0x0(p)
        vmulax.xyzw ACC, vf1, vf9x
        vmadday.xyzw ACC, vf2, vf9y
        vmaddaz.xyzw ACC, vf3, vf9z
        vmaddw.xyzw vf10, vf4, vf9w
        sqc2 vf10, 0x0(r)
        .set reorder
    }
    if (func_0012D0C0(v, c0, 0, obj->xD4) == 1) {
        return 0;
    }
    if (out_dist != 0) {
        *out_dist = v[2] - obj->xD8;
    }
    return 1;
}

void func_001346D0(SortList *list, Cam *cam)
{
    Node *p;
    for (p = D_001F0F10; p != 0; p = p->next) {
        float dist;
        if (!(p->x28 & 4)) {
            Obj *obj = p->obj;
            if (vis_check(obj, cam, &dist)) {
                if (list->count < 500) {
                    SortItem *item = &list->items[list->count];
                    item->obj = obj;
                    item->dist = dist;
                    list->ptrs[list->count] = item;
                    list->count++;
                }
            }
        }
    }
}
