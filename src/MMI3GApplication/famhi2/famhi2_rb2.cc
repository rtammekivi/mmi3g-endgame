/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08d1c69c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c69c(R08d1c69c *s, int k, unsigned **pp) __asm__("FUN_08d1c69c");
unsigned f08d1c69c(R08d1c69c *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 8;
        *pp = q;
    }
    return n;
}

struct R08d1c950 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c950(R08d1c950 *s, int k, unsigned **pp) __asm__("FUN_08d1c950");
unsigned f08d1c950(R08d1c950 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 8;
        *pp = q;
    }
    return n;
}

struct R08d1c9d8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c9d8(R08d1c9d8 *s, int k, unsigned **pp) __asm__("FUN_08d1c9d8");
unsigned f08d1c9d8(R08d1c9d8 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 8;
        *pp = q;
    }
    return n;
}

struct R08d1cc78 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1cc78(R08d1cc78 *s, int k, unsigned **pp) __asm__("FUN_08d1cc78");
unsigned f08d1cc78(R08d1cc78 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 8;
        *pp = q;
    }
    return n;
}
