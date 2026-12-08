/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct NameSrc {
    const char *get() __asm__("FUN_0881f348");
};

struct ModeSink {
    void set(int m) __asm__("FUN_0881e4e0");
    char m_[4];
};

class CBrowserN {
public:
    void f08818314(int mode) __asm__("FUN_08818314");

private:
    char m_0[0x1c8];
    ModeSink m_1c8;
    char m_1cc[0x438 - 0x1cc];
    NameSrc m_438;
};

extern const CHBTraceInfo trace08818314 __asm__("d_09cfc26c");
extern const CHBString expected08818314 __asm__("d_09cfc264");
extern const char fileN[] __asm__("s_096524d0");
extern const char msgA08818314[] __asm__("s_09652f04");
extern const char msgB08818314[] __asm__("s_096547e4");
extern const char msgC08818314[] __asm__("s_09653058");
extern const char msgD08818314[] __asm__("s_096547f4");

void CBrowserN::f08818314(int mode)
{
    CHBTrace trace(&trace08818314);
    CHBString name(m_438.get());
    if (trace.isEnabled(64))
        trace.debug(msgA08818314, name.c_str());
    if (!(name == expected08818314))
        hbAssertFailed(2878, fileN);
    if (trace.isEnabled(64))
        trace.debug(msgB08818314);
    if (mode == 1) {
        trace.info(msgC08818314);
        m_1c8.set(9);
    } else {
        trace.info(msgD08818314);
        m_1c8.set(10);
    }
}
