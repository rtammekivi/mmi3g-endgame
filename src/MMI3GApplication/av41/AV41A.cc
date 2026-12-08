/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6K0db8AC1Eiii=0x08084d2c _ZN6K0db8AD1Ev=0x08084da2 _ZN6K0db8LC1Ev=0x089af1fc _ZN6K0db8LD1Ev=0x089afcd8 _ZN6K0db8EC1Ev=0x0907c9a8 _ZN6K0db8ED1Ev=0x0907ca08 */
#include "CHBTrace.h"

struct K0db8A {
    K0db8A(int a, int b, int c);
    ~K0db8A();
    char m_d[8];
};
struct K0db8E {
    K0db8E();
    ~K0db8E();
    char m_d[16];
};
struct K0db8L {
    K0db8L();
    ~K0db8L();
    void append(const K0db8E &e) __asm__("FUN_089b0d9c");
    int m_count;
    char m_d[24];
};
struct K0db8S {
    int rdA(K0db8A &a) __asm__("FUN_08521d00");
    int rdN(unsigned &n) __asm__("FUN_0805e9d8");
    int rdE(K0db8E &e) __asm__("FUN_0907caa0");
};
int eq0db8(const K0db8A &a, const K0db8A &b) __asm__("FUN_0836a704");

class K0db8C {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual K0db8A get();
    virtual void v4();
    virtual void put(const K0db8L &l);
};

extern const CHBTraceInfo ti089b0db8 __asm__("d_09d084a8");
extern const char w089b0db8[] __asm__("s_09714a38");

void f089b0db8(K0db8C *self, K0db8S *s) __asm__("FUN_089b0db8");
void f089b0db8(K0db8C *self, K0db8S *s)
{
    CHBTrace trace(&ti089b0db8);
    K0db8A a(0, 0, 0);
    K0db8L l;
    K0db8E e;
    unsigned n;
    s->rdA(a);
    s->rdN(n);
    if (eq0db8(a, self->get())) {
        for (unsigned i = 0; i < n; i++) {
            s->rdE(e);
            l.append(e);
        }
        if (l.m_count > 0)
            self->put(l);
    } else
        trace.warning(w089b0db8);
}
