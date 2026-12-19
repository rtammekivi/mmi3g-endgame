/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 */
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"

struct S8439c94 {
    short a;
    short b;
    S8439c94 &operator=(const S8439c94 &o) __asm__("FUN_08439c94");
};

class CObj86027f4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(const CHBString &s);
};

struct Pair0846248c {
    int a;
    int b;
};

struct Data0846248c {
    char pad[8];
    Pair0846248c p;
    inline void set(const Pair0846248c &v) { p = v; }
};

struct Msg0846248c {
    char pad[120];
    Data0846248c d;
};

struct C0846248c {
    Msg0846248c *alloc(int) __asm__("FUN_08462024");
    void send(Msg0846248c *) __asm__("FUN_08093164");
    void f(const Pair0846248c &v) __asm__("FUN_0846248c");
};

void C0846248c::f(const Pair0846248c &v)
{
    Msg0846248c *m = alloc(18);
    m->d.set(v);
    send(m);
}

struct Pair084624c8 {
    int a;
    int b;
};

struct Data084624c8 {
    char pad[36];
    Pair084624c8 p;
    inline void set(const Pair084624c8 &v) { p = v; }
};

struct Msg084624c8 {
    char pad[56];
    Data084624c8 d;
};

struct C084624c8 {
    Msg084624c8 *alloc(int) __asm__("FUN_08462024");
    void send(Msg084624c8 *) __asm__("FUN_08093164");
    void f(const Pair084624c8 &v) __asm__("FUN_084624c8");
};

void C084624c8::f(const Pair084624c8 &v)
{
    Msg084624c8 *m = alloc(22);
    m->d.set(v);
    send(m);
}
