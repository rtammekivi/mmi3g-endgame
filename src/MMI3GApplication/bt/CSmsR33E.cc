/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace898f648 __asm__("d_09d06e4c");
extern const char sE[] __asm__("s_096ff788");
extern const char sA[] __asm__("s_09700abc");
extern const char sB[] __asm__("s_09700ac4");
extern const char sC[] __asm__("s_09700acc");
extern const char sD[] __asm__("s_09700ad4");
extern const char mA[] __asm__("s_09700adc");

void send898e000(void *o, CHBString s) __asm__("FUN_0898e000");

class CSmsR33E {
public:
    void f0898f648(int *a, int b) __asm__("FUN_0898f648");

private:
    char m_0[44];
    void *m_2c;
};

void CSmsR33E::f0898f648(int *a, int b)
{
    CHBTrace trace(&trace898f648);
    CHBString s(sE);
    if (*a == 0) {
        switch (b) {
        case 0x100:
            s = sA;
            break;
        case 0x101:
            s = sB;
            break;
        case 0x105:
            s = sC;
            break;
        default:
            s = sD;
            break;
        }
    } else
        s = sD;
    if (trace.isEnabled(64))
        trace.debug(mA, s.c_str());
    send898e000(m_2c, s);
}
