/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace9cd9930 __asm__("d_09cd9930");
extern const CHBTraceInfo trace9cd993c __asm__("d_09cd993c");
extern const char text94ec12c[] __asm__("s_094ec12c");
extern const char text94ec150[] __asm__("s_094ec150");
extern const char text94ec180[] __asm__("s_094ec180");
extern const char text94ec19c[] __asm__("s_094ec19c");
extern const char text94ec1bc[] __asm__("s_094ec1bc");
extern const char text94ec23c[] __asm__("s_094ec23c");
extern const char fileBrowser[] __asm__("s_094ec4c0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct Impl {
    char m_0[20];
    int m_20;
    char m_24[12];
    int m_36;
    char m_40[24];
    int m_64[2];
    int m_72;
    int m_76;
    int sub() __asm__("FUN_083aa7a4");
    void f083aa9d4(const CHBString &a, int b, int c, int s0, const int &s1) __asm__("FUN_083aa9d4");
    void f083aab58(int a, int b, int c) __asm__("FUN_083aab58");
    void f083aac24(const int &a, int b, int c, int s0) __asm__("FUN_083aac24");
    void f083aaca4(const CHBString &a, const CHBString &b) __asm__("FUN_083aaca4");
    void f083aadd8(const CHBString &a) __asm__("FUN_083aadd8");
    void f083aa844(int v) __asm__("FUN_083aa844");
    void f083aa908(int v) __asm__("FUN_083aa908");
    void f083aa9a8(int a, const int &b, const int &c, const int &d) __asm__("FUN_083aa9a8");
    void f083aa93c(int a, int b, int c, int s0, int s1, int s2, int s3) __asm__("FUN_083aa93c");
};

int c083aa9d4(int o, int h, const CHBString &a, int b, int c, int s0, int s1) __asm__("FUN_08f641a4");
int c083aab58(int o, int h, int a, int b, int c) __asm__("FUN_08f640e8");
int c083aac24(int o, int h, int a, int b, int c, int s0) __asm__("FUN_08f6441c");
int c083aaca4(int o, int h, const CHBString &a, const CHBString &b) __asm__("FUN_08f64070");
int c083aadd8(int o, int h, const CHBString &a) __asm__("FUN_08f64948");
void c083aa844(int o, int *p, int x) __asm__("FUN_08f6449c");
void c083aa908(int o, int *p, int x) __asm__("FUN_08f64650");
void c083aa9a8(int o, int a, int b, int c, int d, int x) __asm__("FUN_08f646d0");
void c083aa93c(int o, int a, int c, int s0, int s1, int b, int s2, int s3, int x) __asm__("FUN_08f6455c");

void Impl::f083aa9d4(const CHBString &a, int b, int c, int s0, const int &s1)
{
    CHBTrace trace(&trace9cd9930);
    trace.info(text94ec12c, a.c_str());
    c083aa9d4(m_36, sub(), a, b, c, s0, s1);
}

void Impl::f083aab58(int a, int b, int c)
{
    CHBTrace trace(&trace9cd993c);
    trace.info(text94ec150);
    c083aab58(m_36, sub(), a, b, c);
}

void Impl::f083aac24(const int &a, int b, int c, int s0)
{
    CHBTrace trace(&trace9cd993c);
    trace.info(text94ec180);
    c083aac24(m_36, sub(), a, b, c, s0);
}

void Impl::f083aaca4(const CHBString &a, const CHBString &b)
{
    CHBTrace trace(&trace9cd9930);
    trace.info(text94ec19c, a.c_str());
    trace.info(text94ec1bc, b.c_str());
    c083aaca4(m_36, sub(), a, b);
}

void Impl::f083aadd8(const CHBString &a)
{
    CHBTrace trace(&trace9cd9930);
    trace.info(text94ec23c, a.c_str());
    c083aadd8(m_36, sub(), a);
}

void Impl::f083aa844(int v)
{
    if (v == m_72)
        return;
    m_72 = v;
    c083aa844(m_36, &m_72, m_20);
}

void Impl::f083aa908(int v)
{
    if (m_76 == v)
        return;
    m_76 = v;
    c083aa908(m_36, &m_76, m_20);
}

void Impl::f083aa9a8(int a, const int &b, const int &c, const int &d)
{
    c083aa9a8(m_36, a, b, c, d, m_20);
}

void Impl::f083aa93c(int a, int b, int c, int s0, int s1, int s2, int s3)
{
    c083aa93c(m_36, a, c, s0, s1, b, s2, s3, m_20);
}

struct BrowserProxy {
    virtual int v0(int a, int b);
    virtual int v1(int a, int b);
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8(void *self);
    virtual int v9();
};

int f083abd78(void *self, BrowserProxy **p, int a, int b) __asm__("FUN_083abd78");
int f083abdac(void *self, BrowserProxy **p, int a, int b) __asm__("FUN_083abdac");
int f083abe18(void *self, BrowserProxy **p) __asm__("FUN_083abe18");

int f083abd78(void *self, BrowserProxy **p, int a, int b)
{
    if (p == 0) {
        hbAssertFailed(120, fileBrowser);
        return 1;
    }
    return (*p)->v0(a, b);
}

int f083abdac(void *self, BrowserProxy **p, int a, int b)
{
    if (p == 0) {
        hbAssertFailed(127, fileBrowser);
        return 1;
    }
    return (*p)->v1(a, b);
}

int f083abe18(void *self, BrowserProxy **p)
{
    if (p == 0) {
        hbAssertFailed(142, fileBrowser);
        return 0;
    }
    return (*p)->v8(self);
}
