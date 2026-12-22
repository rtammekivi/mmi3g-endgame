/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 */
#include "CEngineeringAccessPresCtrlTelephony.h"

extern const char sUndefined[] __asm__("s_096de090");
extern const char sNormal[] __asm__("s_096de09c");
extern const char sWarningLow[] __asm__("s_096de0a4");
extern const char sWarningHigh[] __asm__("s_096de0b0");
extern const char sAlertLow[] __asm__("s_096de0c0");
extern const char sAlertHigh[] __asm__("s_096de0cc");
extern const char sDefault[] __asm__("s_096de0d8");

CHBString temperatureStateName(CEngineeringAccessPresCtrlTelephony *self, const int &state) __asm__("FUN_0893f000");

CHBString temperatureStateName(CEngineeringAccessPresCtrlTelephony *self, const int &state)
{
    switch (state) {
    case 0:
        return sUndefined;
    case 1:
        return sNormal;
    case 2:
        return sWarningLow;
    case 3:
        return sWarningHigh;
    case 4:
        return sAlertLow;
    case 5:
        return sAlertHigh;
    default:
        return sDefault;
    }
}
