typedef struct { char p[0x10]; short n, m; int a; } Hd;
typedef struct { Hd *h; short *c; int z; char *body; } R;
void *func_00120E60(int, int, int); int func_00164360(void); void func_0012C970(char *, int, char **, char **);
R *func_0012C860(char *data, int b) { Hd *h; short *c; int n; R *r; char *q; h = (Hd *)data; data += 0x18; c = &h->n; n = h->n; r = func_00120E60((n << 6) + 0x10 + (n - 1) * 4, 2, 0x10); q = (char *)r; r->z = 0; r->h = h; r->c = c; q += 0x10; r->body = q; q += *r->c << 6; if (!b) b = func_00164360(); func_0012C970(r->body, b, &data, &q); return r; }
