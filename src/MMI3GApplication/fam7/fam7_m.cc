/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct Str13 {
    char *p;
    Str13 &operator=(const Str13 &) __asm__("FUN_080641d0");
    int eq(const Str13 &) const __asm__("FUN_0806d7e8");
};
struct A0846b940 {
    Str13 s;
    int x;
    A0846b940 &assign(const A0846b940 &o) __asm__("FUN_0846b940");
};
A0846b940 &A0846b940::assign(const A0846b940 &o)
{
    if (&o != this) {
        s = o.s;
        x = o.x;
    }
    return *this;
}
struct B0846b988 {
    Str13 s;
    int x;
    int eq(const B0846b988 &o) const __asm__("FUN_0846b988");
};
int B0846b988::eq(const B0846b988 &o) const
{
    if (this == &o)
        return 1;
    int r = s.eq(o.s);
    if (r)
        r = x == o.x;
    return r;
}

struct C0846bb0c {
    int a, b, c;
    Str13 s;
    short h;
    int i;
};
int g0846bb0c(Str13 *, const Str13 *) __asm__("FUN_080641d0");
C0846bb0c *f0846bb0c(C0846bb0c *d, const C0846bb0c *o) __asm__("FUN_0846bb0c");
C0846bb0c *f0846bb0c(C0846bb0c *d, const C0846bb0c *o)
{
    d->a = o->a;
    d->b = o->b;
    d->c = o->c;
    g0846bb0c(&d->s, &o->s);
    d->h = o->h;
    d->i = o->i;
    return d;
}
