typedef struct { int size; char *end; unsigned short a, b; char **head; } H;
H *func_00120E60(int, int, int);
H *func_00121670(int count, int size, int tag)
{
    H *h;
    char *p;
    char *prev;
    int total;
    int n = count;
    int sz = (size + 15) & -16;
    total = n * sz + 16;

    h = func_00120E60(total, tag, 16);
    if (h != 0) {
        h->a = n;
        h->b = n;
        h->size = sz;
        h->end = (char *)(total + (int)h);
        p = (char *)(h + 1);
        prev = 0;
        while (n--) {
            *(char **)p = prev;
            prev = p;
            p += sz;
        }
        h->head = (char **)prev;
    }
    return h;
}
