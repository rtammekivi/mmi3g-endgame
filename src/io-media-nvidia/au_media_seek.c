/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct au_obj;
struct au_vt {
    void *f[5];
    long long (*now)(struct au_obj *);
    void *f2[3];
    int (*seek)(struct au_obj *, int, int, long long, long long);
};
struct au_obj {
    struct au_vt *vt;
};

int f_080b2940(struct au_obj *self, int a, int b, long long c) __asm__("FUN_080b2940");

int f_080b2940(struct au_obj *self, int a, int b, long long c)
{
    struct au_vt *vt = self->vt;
    return vt->seek(self, a, b, c, vt->now(self));
}
