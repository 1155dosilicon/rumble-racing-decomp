typedef struct {
    char pad[0x610];
    char a;
    char b;
} S;

void func_001D7620(S *s) {
    s->a = 4;
    s->b = 0;
}
