/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CEngineeringAccessPresCtrlSystem.h"

extern const char sUnknown[] __asm__("s_096e060c");
extern const char sLightOnEvent[] __asm__("s_096e0614");
extern const char sHardwareEvent[] __asm__("s_096e0624");
extern const char sInternalEvent[] __asm__("s_096e0634");
extern const char sUndefinedReason[] __asm__("s_096e0644");

enum EWakeupReason {
    WAKEUP_UNKNOWN,
    WAKEUP_LIGHT_ON,
    WAKEUP_HARDWARE,
    WAKEUP_INTERNAL
};

void wakeupReasonToString(CEngineeringAccessPresCtrlSystem *self, const EWakeupReason &reason, CHBString &name) __asm__("FUN_08943198");

void wakeupReasonToString(CEngineeringAccessPresCtrlSystem *self, const EWakeupReason &reason, CHBString &name)
{
    switch (reason) {
    case WAKEUP_UNKNOWN:
        name = sUnknown;
        break;
    case WAKEUP_LIGHT_ON:
        name = sLightOnEvent;
        break;
    case WAKEUP_HARDWARE:
        name = sHardwareEvent;
        break;
    case WAKEUP_INTERNAL:
        name = sInternalEvent;
        break;
    default:
        name = sUndefinedReason;
        break;
    }
}
