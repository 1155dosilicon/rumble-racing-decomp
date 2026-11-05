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

unsigned char func_0012D0C0(float *, Cam0 *, int, float);
void func_00133DA0(Obj *);
void func_00133980(Obj *);
void func_00132970(Obj *, Cam *);

inline void load_mtx(float *m)
{
    asm {
        lqc2 vf1, 0x0(m)
        lqc2 vf2, 0x10(m)
        lqc2 vf3, 0x20(m)
        lqc2 vf4, 0x30(m)
    }
}

inline void apply_mtx(float *p, float *r)
{
    asm {
        lqc2 vf9, 0x0(p)
        vmulax.xyzw ACC, vf1, vf9x
        vmadday.xyzw ACC, vf2, vf9y
        vmaddaz.xyzw ACC, vf3, vf9z
        vmaddw.xyzw vf10, vf4, vf9w
        sqc2 vf10, 0x0(r)
    }
}

inline unsigned char vis_check(Obj *obj, Cam *cam)
{
    float v[4];
    Cam0 *c0 = cam->c0;
    float *p;
    float *r;
    if (obj->x110 != 0 && !(cam->arr[obj->x110->xA].flags & 2)) {
        return 0;
    }
    load_mtx(c0->m);
    p = obj->xE0;
    asm { .set reorder }
    r = v;
    apply_mtx(p, r);
    if (func_0012D0C0(v, c0, 0, obj->xD4) == 1) {
        return 0;
    }
    return 1;
}

void func_00134110(Obj *obj, Cam *cam, int flags)
{
    if ((flags & 1) && !vis_check(obj, cam)) {
        return;
    }
    obj->xc |= 0x10000000;
    if (obj->x4 == 3) {
        func_00133DA0(obj);
    } else if (obj->x4 == 2) {
        func_00133980(obj);
    } else {
        func_00132970(obj, cam);
    }
}
