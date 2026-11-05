/* @rodata 0x1E7BF0 */
typedef struct { int v; char p[16]; } E;
extern E D_001EA310[40];

int func_00134BB0(int x)
{
    switch (x) {
    case 0:
    case 1:
    case 2:
    case 13:
    case 14:
    case 16:
        return -1;
    case 3:
    case 4:
        return 28;
    case 5:
    case 9:
    case 10:
    case 11:
        return D_001EA310[x].v;
    case 6:
    case 7:
    case 8:
    case 12:
    case 15:
    case 17:
    case 18:
    case 19:
    default:
        return -2;
    }
}
