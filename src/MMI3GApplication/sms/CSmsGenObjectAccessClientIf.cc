/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CSmsGenObjectAccess.h"

extern const char sCSmsGenObjectAccessClientIfCpp[] __asm__("s_096ee290");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

int CSmsGenObjectAccessClientIf::requestCreate(const int &device, const int &type, const CHBString &name, const int &flags)
{
    if (m_proxy)
        return m_proxy->requestCreate(this, device, type, name, flags);
    hbAssertFailed(2041, sCSmsGenObjectAccessClientIfCpp);
    return 0;
}
