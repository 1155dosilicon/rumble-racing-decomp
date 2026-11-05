typedef struct { char p[6]; unsigned char id; char act; } N;
typedef struct { N *head; N *tail; int cnt; int pad; } L;
extern L D_001F3200[1], D_001F31F0[1];
void func_001ADC10(L *, N *);
void func_001ADBD0(L *, N *);
void func_001AD9E0(int, int, int, int, float, float);
int func_001AD8F0(int a, int b, float x, float y)
{
    N *n = D_001F3200[0].head;
    if ((short)a < -1) return -1;
    if (D_001F3200[0].cnt) {
        func_001ADC10(D_001F3200, n);
    } else {
        return -1;
    }
    func_001ADBD0(D_001F31F0, n);
    func_001AD9E0(0, a, b, n->id, x, y);
    n->act = 1;
    return n->id;
}
