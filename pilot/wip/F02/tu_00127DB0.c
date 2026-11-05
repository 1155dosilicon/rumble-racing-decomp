typedef struct H { int a; int size; int b; } H;
void *func_00127DB0(char *base, unsigned size, int a, int b)
{
    H *r = 0; unsigned char found = 0; H *h = (H *)base;
    while (!found && (unsigned)((char *)h - base) < size) {
        r = h;
        found = r->b == b && r->a == a;
        if (!found) h = (H *)((char *)h + r->size);
    }
    return r;
}
