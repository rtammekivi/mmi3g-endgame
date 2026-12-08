/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S087c2fccC2Ev=0x087c2fcc _ZTV9S087c2fcc=0x0961441c _ZN12Base087cdc5cC2Ev=0x087936a0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9S087cdc5cC2Ev=0x087cdc5c _ZTV9S087cdc5c=0x096259a4 */
#include "CHBTrace.h"
#pragma interface

class S087c2fcc {
public:
    S087c2fcc();
    virtual ~S087c2fcc();

private:
    int m_4;
    long long m_8 __attribute__((aligned(4)));
    int m_10;
};

S087c2fcc::S087c2fcc() : m_4(0), m_8(0), m_10(0)
{
}

class Base087cdc5c {
public:
    Base087cdc5c();
    virtual ~Base087cdc5c();

private:
    char m_pad[12];
};

extern char o087cdc5c __asm__("d_09a31390");

class S087cdc5c : public Base087cdc5c {
public:
    S087cdc5c();
    virtual ~S087cdc5c();

private:
    int m_10;
    long long m_14 __attribute__((aligned(4)));
    char *m_1c;
};

S087cdc5c::S087cdc5c() : m_10(0), m_14(0), m_1c(&o087cdc5c)
{
}

struct Fwd087b9b00 {
    char m_pad[0x418];
    int m_418;
    char m_pad2[0x468 - 0x41c];
    int m_468;
    void f(int a) __asm__("FUN_087b9b00");
};

int fn0918d7c0(int a, int b, int c, int d) __asm__("FUN_0918d7c0");

void Fwd087b9b00::f(int a)
{
    int x = m_418;
    __asm__("" : "+r"(x));
    fn0918d7c0(m_468, x, 0, a);
}

class Obj087d0b0c {
public:
    virtual void v0(int a, void *b);
};

extern const CHBTraceInfo trace087d0b0c __asm__("d_09cfa450");
void f087d0abc(char *self) __asm__("FUN_087d0abc");
void f087d0b0c(char *self) __asm__("FUN_087d0b0c");

void f087d0b0c(char *self)
{
    CHBTrace trace(&trace087d0b0c);
    Obj087d0b0c *o = *(Obj087d0b0c **)(self + 20);
    f087d0abc(self);
    if (o) {
        char *s = self + 124;
        __asm__("" : "+r"(s));
        char *b = self + 88;
        if (*(int *)(s + 4) > 0)
            o->v0(1, b);
        else
            o->v0(2, b);
    }
}

class Tgt087c2bdc {
public:
    void v0();
};

extern const CHBTraceInfo trace087c2bdc __asm__("d_09cfa198");
extern const char s087c2bdc[] __asm__("s_09613888");

struct Cls087c2bdc {
    void f(void *a) __asm__("FUN_087c2bdc");
    char m_pad0[4];
    Tgt087c2bdc *m_4;
    void (Tgt087c2bdc::*m_8)(void *);
    void *m_16;
};

void Cls087c2bdc::f(void *a)
{
    CHBTrace trace(&trace087c2bdc);
    if (m_16 && a == m_16 && m_4)
        ((*m_4).*m_8)(a);
    else
        trace.warning(s087c2bdc);
}
