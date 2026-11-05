typedef struct { float t; unsigned char r, g, b, a; int pad; } Key;
typedef struct { char pad[0x10]; Key k[1]; } Ramp;
extern char *D_001E9AB0;
void func_0012B0B0(Ramp *);

void func_0012B980(unsigned char i, float t, float *c)
{
    Key *k;
    Ramp *ramp;

    ramp = (Ramp *)(D_001E9AB0 + 0x3c);
    k = &ramp->k[i];
    k->t = t;
    k->r = c[0] * 255.0f;
    k->g = c[1] * 255.0f;
    k->b = c[2] * 255.0f;
    k->a = c[3] * 255.0f;
    func_0012B0B0(ramp);
}
