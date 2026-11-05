typedef struct {
    float x, y, z, w;
} Vec4 __attribute__((aligned(16)));

typedef struct Node1BF100 {
    char pad[0x2C0];
    struct Node1BF100 *next;
} Node1BF100;

typedef struct {
    char pad[0x57E40];
    Node1BF100 *head;
} Inner1BF100;

typedef struct {
    int unk0;
    int unk4;
    Inner1BF100 *unk8;
    int unkC;
} Global1ED8E8;

typedef struct {
    int unk0;
    int pad[3];
    Vec4 vec;
} Global1ED8EC;

extern Global1ED8E8 *D_001ED8E8;
extern Global1ED8EC *D_001ED8EC;

void func_001BE750(void);
void func_001BEC10(Node1BF100 *, int);
void func_001BEB40(void);

inline void qcpy(int *d, int *s)
{
    asm { .set noreorder; lq t0, 0(s); sq t0, 0(d); .set reorder }
}

void func_001BF100(int arg0)
{
    Node1BF100 *p;
    if (D_001ED8E8->unkC != 0) {
        func_001BE750();
        p = D_001ED8E8->unk8->head;
    loop:
        if (p != 0) {
            func_001BEC10(p, arg0);
            p = p->next;
            goto loop;
        }
        func_001BEB40();
    }
}

void func_001BF180(void)
{
    Vec4 v;
    D_001ED8EC->unk0 = 0;
    v.x = 0.1f;
    v.y = 0.1f;
    v.z = 0.0f;
    v.w = 1.0f;
    qcpy((int *)&D_001ED8EC->vec, (int *)&v);
}

void func_001BF1D0(void)
{
}
