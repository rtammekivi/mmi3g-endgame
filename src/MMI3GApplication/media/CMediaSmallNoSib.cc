/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9T087b1e38C1Ev=0x087b1e38 */
#include "CHBString.h"

extern char vtab960bed0[] __asm__("d_0960bed0");
void base80757a0(void *p) __asm__("FUN_080757a0");

struct T087b1e38 {
    T087b1e38() __asm__("FUN_087b1e38");
    void *m_vptr;
};

T087b1e38::T087b1e38()
{
    m_vptr = vtab960bed0;
    base80757a0(this);
}

struct POD12 {
    int a;
    int b;
    int c;
};

struct T087b04bc {
    T087b04bc &operator=(const T087b04bc &r) __asm__("FUN_087b04bc");
    POD12 m_p;
    CHBString m_s;
};

T087b04bc &T087b04bc::operator=(const T087b04bc &r)
{
    int a = r.m_p.a;
    int c = r.m_p.c;
    m_p.a = a;
    m_p.b = r.m_p.b;
    m_p.c = c;
    m_s = r.m_s;
    return *this;
}

struct T087b5aa0 {
    void dec() __asm__("FUN_087b5aa0");
    int m_n;
};

void T087b5aa0::dec()
{
    int n = m_n;
    if (n > 0)
        n--;
    else
        n = 0;
    m_n = n;
}
