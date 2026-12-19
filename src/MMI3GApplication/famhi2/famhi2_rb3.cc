/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08d1c842 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c842(R08d1c842 *s, int k, unsigned **pp) __asm__("FUN_08d1c842");
unsigned f08d1c842(R08d1c842 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 16;
        *pp = q;
    }
    return n;
}

struct R08d1cc3e {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1cc3e(R08d1cc3e *s, int k, unsigned **pp) __asm__("FUN_08d1cc3e");
unsigned f08d1cc3e(R08d1cc3e *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 16;
        *pp = q;
    }
    return n;
}

struct R08d1ce6c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1ce6c(R08d1ce6c *s, int k, unsigned **pp) __asm__("FUN_08d1ce6c");
unsigned f08d1ce6c(R08d1ce6c *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 16;
        *pp = q;
    }
    return n;
}

struct R08d1cf90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1cf90(R08d1cf90 *s, int k, unsigned **pp) __asm__("FUN_08d1cf90");
unsigned f08d1cf90(R08d1cf90 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 16;
        *pp = q;
    }
    return n;
}
