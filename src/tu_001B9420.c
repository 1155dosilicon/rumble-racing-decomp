extern void func_001B7FE0(unsigned char);
extern void func_001ABF60(int);
extern void func_00126680(void);
extern int func_00125F30(void *, int);
extern void *func_001B8530(void);
extern void *func_001B86E0(int, void *);
extern void func_001B9090(void *, void *, void *);
extern void func_001B8650(void *);
extern void func_00125E30(int);

void func_001B9420(void *a0, void *a1, void *a2, unsigned char a3) {
    int fd;
    void *s;

    func_001B7FE0(a3 | 1);
    func_001ABF60(0);
    func_00126680();
    fd = func_00125F30(a0, 0);
    if (fd != -1) {
        s = func_001B8530();
        func_001B86E0(0, s);
        func_001B9090(s, a1, a2);
        func_001B8650(s);
        func_001ABF60(0);
        func_00125E30(fd);
    }
    func_001ABF60(1);
}
