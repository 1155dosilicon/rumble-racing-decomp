typedef struct H { int a; int size; int b; } H;
void *func_00127D30(char *base, unsigned size, int a, int b)
{
    H *h; unsigned char found;
    if (b == 0) return 0;
    h = (H *)base; found = 0;
    while (!found && (unsigned)((char *)h - base) < size) {
        found = h->b == b && h->a == a;
        if (!found) h = (H *)((char *)h + h->size);
    }
    return h + 1;
}
