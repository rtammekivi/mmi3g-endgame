/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0905a318 __asm__("d_09d7deec");
int g0905a318(void *) __asm__("FUN_0906b4a8");
int f0905a318(void *self, void *p) __asm__("FUN_0905a318");
int f0905a318(void *self, void *p)
{
    CHBTrace t(&ti0905a318);
    return g0905a318(p);
}


void *new0905e7fc(unsigned) __asm__("FUN_0807e738");
void ctor0905e7fc(void *, char *, int, int) __asm__("FUN_0905f7c8");
void *f0905e7fc(void *self, int *p) __asm__("FUN_0905e7fc");
void *f0905e7fc(void *self, int *p)
{
    void *m = new0905e7fc(80);
    if (m)
        ctor0905e7fc(m, (char *)p + 8, 0x202, *p);
    return m;
}


struct CHBString {
    CHBString &operator=(const CHBString &o) __asm__("FUN_080641d0");
    int m_0;
};

struct S09076748 {
    S09076748 &operator=(const S09076748 &o) __asm__("FUN_09076748");
    int m_0;
    CHBString m_4;
};
S09076748 &S09076748::operator=(const S09076748 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
    }
    return *this;
}

struct S09132f90 {
    S09132f90 &operator=(const S09132f90 &o) __asm__("FUN_09132f90");
    int m_0;
    CHBString m_4;
    CHBString m_8;
};
S09132f90 &S09132f90::operator=(const S09132f90 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
    }
    return *this;
}

struct S09133010 {
    S09133010 &operator=(const S09133010 &o) __asm__("FUN_09133010");
    CHBString m_0;
    CHBString m_4;
    int m_8;
};
S09133010 &S09133010::operator=(const S09133010 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
    }
    return *this;
}

struct T0912402c {
    char m_0[0x15c];
};
void copy0912402c(T0912402c *, const T0912402c *) __asm__("FUN_09123f94");
void swap0912402c(T0912402c *, T0912402c *) __asm__("FUN_09123ec8");
void dtor0912402c(T0912402c *) __asm__("FUN_0887d5cc");
T0912402c *f0912402c(T0912402c *self, const T0912402c *o) __asm__("FUN_0912402c");
T0912402c *f0912402c(T0912402c *self, const T0912402c *o)
{
    if (self != o) {
        T0912402c t;
        copy0912402c(&t, o);
        swap0912402c(self, &t);
        dtor0912402c(&t);
    }
    return self;
}

int g09129e60(void *, void *) __asm__("FUN_09129de0");
int f09129e60(void *a, void *b) __asm__("FUN_09129e60");
int f09129e60(void *a, void *b)
{
    return g09129e60(b, a);
}

void a09131030(char *) __asm__("FUN_0907505e");
void b09131030(void *, char *) __asm__("FUN_09130f74");
void f09131030(char *self, void *p) __asm__("FUN_09131030");
void f09131030(char *self, void *p)
{
    a09131030(self + 44);
    b09131030(p, self);
}

void *clr0912eb18(char *, int, unsigned) __asm__("FUN_08049910");
void post0912eb18(char *, unsigned) __asm__("FUN_0912de24");
void f0912eb18(char *self, int v) __asm__("FUN_0912eb18");
void f0912eb18(char *self, int v)
{
    clr0912eb18(self + 124, v, 44);
    post0912eb18(self, 0xc0000006);
}


struct S091549ca {
    unsigned char m_0, m_1, m_2;
    void init() __asm__("FUN_091549ca");
};
void S091549ca::init()
{
    m_0 = 0;
    m_1 = 0;
    m_2 = 1;
}

struct S09154e62 {
    int m_0, m_4;
    unsigned char m_8;
    bool operator==(const S09154e62 &o) const __asm__("FUN_09154e62");
};
bool S09154e62::operator==(const S09154e62 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_4 == o.m_4;
            if (r)
                r = m_8 == o.m_8;
        }
    }
    return r;
}

struct S0915fdb8 {
    unsigned char m_0, m_1;
    bool operator==(const S0915fdb8 &o) const __asm__("FUN_0915fdb8");
};
bool S0915fdb8::operator==(const S0915fdb8 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r)
            r = m_1 == o.m_1;
    }
    return r;
}

char *mk09157b80(char *, int) __asm__("FUN_091579e4");
int set09157b80(char *, void *) __asm__("FUN_09154d98");
void snd09157b80(char *, char *) __asm__("FUN_08093164");
void f09157b80(char *self, void *a) __asm__("FUN_09157b80");
void f09157b80(char *self, void *a)
{
    char *m = mk09157b80(self, 5);
    char *q = m + 56;
    set09157b80(q + 96, a);
    snd09157b80(self, m);
}

struct S091787f8 {
    char m_0;
    int m_4, m_8, m_12, m_16;
    char m_20;
    void copy(const S091787f8 &o) __asm__("FUN_091787f8");
};
void S091787f8::copy(const S091787f8 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_16 = o.m_16;
    m_20 = o.m_20;
}

void post0916e040(char *, unsigned) __asm__("FUN_0916d588");
void f0916e040(char *self, const int *v) __asm__("FUN_0916e040");
void f0916e040(char *self, const int *v)
{
    char *p = self + 0xbc;
    struct P { int a, b; };
    *(P *)(p + 20) = *(const P *)v;
    post0916e040(self, 0xc0000005);
}
