/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct au_sub {
    char pad[24];
    long long base;
    long long t;
};
struct au_obj {
    void *vt;
    char pad[76];
    char lock[44];
    struct au_sub sub;
    char pad2[48];
    void *list;
    float rate;
    float dir;
};
struct au_guard {
    int a;
    int b;
};

extern const long long d_082a6a18 __asm__("d_082a6a18");
void f_08165640(struct au_guard *g, void *lock) __asm__("FUN_08165640");
void f_08165740(struct au_guard *g) __asm__("FUN_08165740");

long long f_080b2820(struct au_obj *self, long long t) __asm__("FUN_080b2820");

long long f_080b2820(struct au_obj *const self, long long t)
{
    struct au_guard g;
    double rate;

    f_08165640(&g, self->lock);
    if (t == d_082a6a18) {
        f_08165740(&g);
        return 0;
    }
    rate = self->rate;
    if (rate != 0.0) {
        long long r = self->sub.t + (long long)((double)(t - self->sub.base) / rate);
        f_08165740(&g);
        return r;
    }
    if (self->dir > 0.0 && t < self->sub.base) {
        f_08165740(&g);
        return 0;
    }
    if (self->dir < 0.0 && t > self->sub.base) {
        f_08165740(&g);
        return 0;
    }
    f_08165740(&g);
    return -1;
}
