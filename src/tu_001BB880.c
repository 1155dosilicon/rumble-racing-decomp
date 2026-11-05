typedef struct {
    float val;
    float step;
} Osc;

extern Osc D_001ED790[11];

void func_001BB880(void) {
    int i = 0;
    Osc *p = D_001ED790;
    do {
        if (!(p->val + p->step < 1.0f) || p->val + p->step <= 0.0f) {
            p->step = -p->step;
        }
        i++;
        p->val += p->step;
        p++;
    } while (i < 11);
}
