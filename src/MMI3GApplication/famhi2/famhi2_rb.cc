/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08d1c488 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c488(R08d1c488 *s, int k, unsigned **pp) __asm__("FUN_08d1c488");
unsigned f08d1c488(R08d1c488 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 32;
        *pp = q;
    }
    return n;
}

struct R08d1c4c2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c4c2(R08d1c4c2 *s, int k, unsigned **pp) __asm__("FUN_08d1c4c2");
unsigned f08d1c4c2(R08d1c4c2 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 32;
        *pp = q;
    }
    return n;
}

struct R08d1c808 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c808(R08d1c808 *s, int k, unsigned **pp) __asm__("FUN_08d1c808");
unsigned f08d1c808(R08d1c808 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 64;
        *pp = q;
    }
    return n;
}

struct R08d1c8c8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1c8c8(R08d1c8c8 *s, int k, unsigned **pp) __asm__("FUN_08d1c8c8");
unsigned f08d1c8c8(R08d1c8c8 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 32;
        *pp = q;
    }
    return n;
}

struct R08d1cb44 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1cb44(R08d1cb44 *s, int k, unsigned **pp) __asm__("FUN_08d1cb44");
unsigned f08d1cb44(R08d1cb44 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 32;
        *pp = q;
    }
    return n;
}

struct R08d1cc04 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1cc04(R08d1cc04 *s, int k, unsigned **pp) __asm__("FUN_08d1cc04");
unsigned f08d1cc04(R08d1cc04 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 64;
        *pp = q;
    }
    return n;
}

struct R08d1cd98 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int read(int, unsigned **);
};
unsigned f08d1cd98(R08d1cd98 *s, int k, unsigned **pp) __asm__("FUN_08d1cd98");
unsigned f08d1cd98(R08d1cd98 *s, int k, unsigned **pp)
{
    unsigned n = 0;
    unsigned *p = (unsigned *)n;
    if (s->read(k, &p) == 1) {
        unsigned *q = p;
        n = *q++ * 4 / 32;
        *pp = q;
    }
    return n;
}
