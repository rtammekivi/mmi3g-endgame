/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

int getValue22A(void *p) __asm__("FUN_0881f348");
int getValue22B(void *p, int a) __asm__("FUN_0881f358");
void send22A(void *p, const int *v) __asm__("FUN_0881ddfc");

extern const CHBTraceInfo trace08815f2c __asm__("d_09cfc3c8");
extern const char text08815f2c[] __asm__("s_09653b60");

class CBrowser22A {
public:
    void f08815f2c(const CHBString &a) __asm__("FUN_08815f2c");

private:
    char m_pad0[456];
    char m_1c8[1];
    char m_pad1c9[623];
    char m_438[1];
    char m_pad439[43];
    CHBString m_464;
};

void CBrowser22A::f08815f2c(const CHBString &a)
{
    CHBTrace trace(&trace08815f2c);
    if (trace.isEnabled(64)) {
        int value = getValue22A(m_438);
        trace.debug(text08815f2c, value, a.c_str());
    }
    int v = getValue22B(m_438, 1);
    if (v)
        m_464 = a;
    send22A(m_1c8, &v);
}
