typedef struct { char pad[0x97C]; int a[3]; int b[3]; } G;
typedef struct { int v; char pad[0x1C]; int i; int w; } P;
extern G *D_001F28FC;
void func_001A7560(P *p)
{
    D_001F28FC->a[p->i] = p->v;
    D_001F28FC->b[p->i] = p->w;
}
