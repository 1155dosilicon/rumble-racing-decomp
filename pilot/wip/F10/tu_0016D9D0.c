typedef struct {
    char pad0[0x40];
    float x;
    float y;
    float z;
    char pad1[0x18];
    float r;
} Sub10;

typedef struct Node {
    char pad0[0x10];
    Sub10 sub;
    char pad1[0x34];
    void (*fn)(int, struct Node *, struct Node *, int);
    char pad2[0x24];
    unsigned int xD4;
} Node;

int func_0016DAE0(Sub10 *, Sub10 *);

inline float my_sqrt(float x)
{
    float r;
    asm {
        sqrt.s r, x
    }
    return r;
}

void func_0016D9D0(Node *a0, Node *a1)
{
    Sub10 *p0 = &a0->sub;
    Sub10 *p1 = &a1->sub;
    float dz;
    float dx = a0->sub.x - a1->sub.x;
    float d2;
    float r;
    float dist;

    dz = a0->sub.z - a1->sub.z;
    d2 = dx * dx + dz * dz;
    asm {
        .set noreorder
        sqrt.s dist, f3
        .set reorder
    }
    r = a0->sub.r + a1->sub.r;

    if (dist < r) {
        float dy = p0->y - p1->y;
        if (my_sqrt(d2 + dy * dy) < r) {
            if (func_0016DAE0(p0, p1) != 0) {
                if (!(a1->xD4 & 0x00800000)) {
                    a0->fn(8, a0, a1, 0);
                }
                if (!(a0->xD4 & 0x00800000)) {
                    a1->fn(8, a1, a0, 1);
                }
            }
        }
    }
}
