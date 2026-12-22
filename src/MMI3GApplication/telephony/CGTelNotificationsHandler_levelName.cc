/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 */
#include "CGTelNotificationsHandler.h"

extern const char levelNone[] __asm__("s_0950b3fc");
extern const char levelInitial[] __asm__("s_0950b404");
extern const char levelValidPhone[] __asm__("s_0950b40c");
extern const char levelPhoneAttached[] __asm__("s_0950b418");
extern const char levelPowerOn[] __asm__("s_0950b428");
extern const char levelNoLock[] __asm__("s_0950b434");
extern const char levelUnknown[] __asm__("s_0950b43c");

CHBString CGTelNotificationsHandler::levelName(int level) const
{
    switch (level) {
    case 0:
        return CHBString(levelNone);
    case 1:
        return CHBString(levelInitial);
    case 2:
        return CHBString(levelValidPhone);
    case 3:
        return CHBString(levelPhoneAttached);
    case 4:
        return CHBString(levelPowerOn);
    case 5:
        return CHBString(levelNoLock);
    }
    return CHBString(levelUnknown);
}
