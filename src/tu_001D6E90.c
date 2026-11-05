void func_001D6E90(char *s, int n, int pad) {
    int d;
    if (!pad && n < 10) {
        s[0] = n + '0';
        s[1] = ' ';
    } else {
        d = n / 10;
        if (d != 0 || pad) {
            s[0] = d + '0';
        } else {
            s[0] = ' ';
        }
        s[1] = (n - d * 10) + '0';
    }
}
