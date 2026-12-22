/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CNavDeviceLocationInputCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char proxyFile[] __asm__("s_0940f26c");

void copyLocationValues(CLocationValue *destination, const CLocationValue *source, int count)
{
    if ((destination == 0 || source == 0 || count < 0) != 0) {
        hbAssertFailed(51, proxyFile);
        return;
    }
    while (count-- > 0)
        destination[count] = source[count];
}
