/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct au_obj;
struct au_vt {
    void *f[5];
    long long (*now)(struct au_obj *);
    void *f2[3];
    int (*seek)(struct au_obj *, int, int, long long, long long);
};
struct au_sub {
    char pad[24];
    long long base;
    long long t;
};
struct au_obj {
    struct au_vt *vt;
    char pad[76];
    char lock[44];
    struct au_sub sub;
    char pad2[48];
    void *list;
    float rate;
    float dir;
    char pad3[8];
    long long x;
};
struct au_guard {
    int a;
    int b;
};

extern const long long d_082a6a18 __asm__("d_082a6a18");
void f_08165640(struct au_guard *g, void *lock) __asm__("FUN_08165640");
void f_08165740(struct au_guard *g) __asm__("FUN_08165740");

long long f_080b2820(struct au_obj *self, long long t) __asm__("FUN_080b2820");
int f_080b2940(struct au_obj *self, int a, int b, long long c) __asm__("FUN_080b2940");

long long f_080b2820(struct au_obj *self, long long t)
{
    struct au_guard g;
    double rate;
    long long r;

    f_08165640(&g, self->lock);
    if (t == d_082a6a18)
        goto zero;
    rate = self->rate;
    if (rate == 0.0) {
        if (self->dir > 0.0 && t < self->sub.base)
            goto zero;
        if (self->dir < 0.0 && t > self->sub.base)
            goto zero;
        f_08165740(&g);
        return -1;
    }
    r = (long long)((double)(t - self->sub.base) / rate) + self->sub.t;
    f_08165740(&g);
    return r;
zero:
    f_08165740(&g);
    return 0;
}

int f_080b2940(struct au_obj *self, int a, int b, long long c)
{
    struct au_vt *vt = self->vt;
    return vt->seek(self, a, b, c, vt->now(self));
}
