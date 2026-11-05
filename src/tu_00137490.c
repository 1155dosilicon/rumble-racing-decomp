/* @rodata 0x001E7C40 */

typedef struct {
    char pad[0xAAC];
    unsigned char bAAC[0x30];
    char cADC;
} S;

void func_00120330(void *, void *, int);

void func_00137490(S *s)
{
    unsigned char buf[0x30];
    char n = 0;
    int i = 1;

    while (i < s->cADC) {
        unsigned char c1 = s->bAAC[i];
        unsigned char c0 = s->bAAC[i - 1];
        if (c1 == c0) {
            switch (c0) {
            case 2:
                c0 = 8;
                break;
            case 3:
                c0 = 9;
                break;
            case 4:
                c0 = 10;
                break;
            case 5:
                c0 = 11;
                break;
            case 0:
                c0 = 6;
                break;
            case 1:
            default:
                c0 = 7;
                break;
            }
            buf[n++] = c0;
            i += 2;
            if (i == s->cADC) {
                buf[n++] = s->bAAC[i - 1];
            }
        } else {
            buf[n++] = c0;
            i += 1;
            if (i == s->cADC) {
                buf[n++] = c1;
            }
        }
    }
    func_00120330(s->bAAC, buf, n);
    s->cADC = n;
}
