typedef struct { char p[0x18]; short x18, x1a; int x1c, x20; char x24[4]; } S;
typedef struct { int x0; S *x4; } A;
int func_00126AD0(int, int, int, int);
int func_0016C220(char *);
void func_00127770(A *a)
{
    S *s = a->x4;
    if (func_00126AD0(s->x1c, 0, -1, 0) != 0) {
        if (s->x18 > 0) {
            s->x18--;
        }
        s->x1a++;
        func_00126AD0(s->x20, 0, -1, func_0016C220(s->x24));
    }
}
