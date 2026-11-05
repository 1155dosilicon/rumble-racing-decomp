typedef struct { char p[0x44]; void *x44, *x48, *x4c, *x50; } S;
extern S *D_001F21C0;
extern int D_001F22B8, D_001F21E0, D_001F21DC, D_001F21D8;
void func_001268A0(void)
{
    D_001F21C0->x44 = &D_001F22B8;
    D_001F21C0->x48 = &D_001F21E0;
    D_001F21C0->x4c = &D_001F21DC;
    D_001F21C0->x50 = &D_001F21D8;
}
