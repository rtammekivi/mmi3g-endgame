/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace0883126c __asm__("d_09cfd04c");
extern const char msg0883126c[] __asm__("s_096606dc");
extern const char str0883126c[] __asm__("s_096604e8");

struct Slot1bc {
    char m_0[40];
    int m_28;
};

class CBthsHmi18 {
public:
    void f0883126c(unsigned a, int b) __asm__("FUN_0883126c");
    void send(int b, const CHBString &s) __asm__("FUN_086b1a6c");
    void level(int v) __asm__("FUN_086b1aec");

private:
    char m_0[0x1bc];
    Slot1bc m_1bc;
};

void CBthsHmi18::f0883126c(unsigned a, int b)
{
    CHBTrace trace(&trace0883126c);
    trace.info(msg0883126c, a, b);
    send(b, str0883126c);
    level((signed char)(m_1bc.m_28 + (a >> 2)));
    if (a > 99)
        m_1bc.m_28 = 75;
}
