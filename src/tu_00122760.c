extern char D_001EF0B0[16], D_001EF220[16], D_001EF130[16], D_001EF2A0[16], D_001EF050[16];
extern int D_001EF384;
extern short D_001EF380;
void func_00101900(void *, int, int, int);
void func_00101B68(void *, int, int, int);
int func_00100A18(int);
void func_00109620(int);
void func_00101ED8(void *, int);
void func_00100AB0(int, int);
void func_00122760(void)
{
    func_00101900((D_001EF384 & 1) ? D_001EF220 : D_001EF0B0, 0x800, 0x800, D_001EF380);
    func_00101B68((D_001EF384 & 1) ? D_001EF2A0 : D_001EF130, 0x800, 0x800, D_001EF380);
    D_001EF384++;
    D_001EF380 = !func_00100A18(0);
    func_00109620(0);
    func_00101ED8(D_001EF050, D_001EF384);
    func_00100AB0(0, 0);
}
