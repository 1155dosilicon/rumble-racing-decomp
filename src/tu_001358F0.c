extern void *D_001F26E0;

void func_0015EA40(float);
void func_00134830(float);
void func_00173C10(float);
void func_00170A70(void *, float);
void func_001A9D50(float);
void func_001AB320(float);
void func_001B99C0(float);
void func_001C03E0(float);
void func_001C2D70(float);
void func_001CDC00(float);
void func_001D7AA0(float);
void func_001497B0(float);

void func_001358F0(float dt)
{
    func_0015EA40(dt);
    func_00134830(dt);
    func_00173C10(dt);
    if (D_001F26E0 != 0) {
        func_00170A70(D_001F26E0, dt);
    }
    func_001A9D50(dt);
    func_001AB320(dt);
    func_001B99C0(dt);
    func_001C03E0(dt);
    func_001C2D70(dt);
    func_001CDC00(dt);
    func_001D7AA0(dt);
    func_001497B0(dt);
}
