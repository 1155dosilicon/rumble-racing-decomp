typedef struct {
    int x0;
    float x, y, z;
    int pad[4];
} Entry32;

typedef struct {
    char pad0[0xF0];
    float xF0;
    char pad1[0xC];
    char x100[0xC];
    int x10C;
    int x110;
    char pad2[0x3C];
    char x150[4];
} Obj;

typedef struct Node {
    struct Node *next;
    Obj *obj;
} Node;

extern Node *D_001F0F10;
extern Entry32 *D_001F2740;

int func_00175000(void *, int);
float func_00162670(void *, float *, void *);

void func_0012FAD0(void)
{
    Node *p;
    for (p = D_001F0F10; p != 0; p = p->next) {
        if (p->obj->x110 == 0) {
            int idx = func_00175000(p->obj->x150, 1);
            if (idx >= 0) {
                float v[4];
                v[0] = D_001F2740[idx].x;
                v[1] = D_001F2740[idx].y;
                v[2] = D_001F2740[idx].z;
                v[3] = 1.0f;
                p->obj->xF0 = func_00162670(&p->obj->x110, v, p->obj->x100);
                p->obj->x10C = 0;
            }
        }
    }
}
