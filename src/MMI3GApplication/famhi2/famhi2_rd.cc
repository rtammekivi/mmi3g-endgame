/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08d1c604 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c604(R08d1c604 *s, int k, unsigned **pp) __asm__("FUN_08d1c604");
unsigned f08d1c604(R08d1c604 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 20;
        *pp = q;
    }
    return n;
}

struct R08d1c650 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c650(R08d1c650 *s, int k, unsigned **pp) __asm__("FUN_08d1c650");
unsigned f08d1c650(R08d1c650 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 20;
        *pp = q;
    }
    return n;
}

struct R08d1caac {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1caac(R08d1caac *s, int k, unsigned **pp) __asm__("FUN_08d1caac");
unsigned f08d1caac(R08d1caac *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 20;
        *pp = q;
    }
    return n;
}

struct R08d1cfcc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1cfcc(R08d1cfcc *s, int k, unsigned **pp) __asm__("FUN_08d1cfcc");
unsigned f08d1cfcc(R08d1cfcc *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 20;
        *pp = q;
    }
    return n;
}

struct R08d1d0a4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1d0a4(R08d1d0a4 *s, int k, unsigned **pp) __asm__("FUN_08d1d0a4");
unsigned f08d1d0a4(R08d1d0a4 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 20;
        *pp = q;
    }
    return n;
}

struct R08d1d0f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1d0f0(R08d1d0f0 *s, int k, unsigned **pp) __asm__("FUN_08d1d0f0");
unsigned f08d1d0f0(R08d1d0f0 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 52;
        *pp = q;
    }
    return n;
}
