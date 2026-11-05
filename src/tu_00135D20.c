typedef struct {
    char pad0[0x74];
    float f74;
    char pad1[0x80];
    float fF8;
    float fFC;
    float f100;
    int x104;
    int x108;
    char pad2[0x68];
    float f174;
    int x178;
    int x17C;
    int x180;
} S;

void func_00135D20(S *s)
{
    if (s->x180 != 0) {
        float a = s->f174;
        float m = s->f74;
        if (a > m) {
            m = a;
        }
        s->fF8 = 0.899999976f * m;
    } else {
        s->fF8 = s->f74;
    }
    s->fFC = 0.0f;
    s->f100 = 0.100000001f;
    s->x108 = 0;
    s->x104 = 0;
}
