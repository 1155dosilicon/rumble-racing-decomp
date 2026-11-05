typedef struct {
    int v[5];
} Slot;

typedef struct {
    char pad[0x878];
    Slot slots[2][1];
} S;

extern S D_00245410[];
extern int D_001F4B98;

Slot *func_001C4CA0(int i, int j)
{
    if (D_001F4B98 == 1) {
        if (i >= 0 && i <= 1 && j >= 0 && j <= 0) {
            return &D_00245410->slots[i][j];
        }
    }
    return 0;
}
