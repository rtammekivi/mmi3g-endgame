/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN14CHBServiceBaseC2Ev=0x08075388 _ZN17CSPSwdlClientStubC2Ev=0x086bf72c _ZN12CSWDLDisplayC1Ev=0x086b136c _ZTV12CSWDLDisplay=0x095c4928 _ZN18CSWDLDisplayClientC1ERK9CHBStringi=0x086d7458 */
#include "CSWDLDisplay.h"
#include "CASWDownloadCtrlDataContainerCore.h"

extern const char s_prefix[] __asm__("s_095c4960");
extern const char s_wide[] __asm__("s_095c4964");
extern const char s_small[] __asm__("s_095c496c");

CSWDLDisplay::CSWDLDisplay()
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    int display = 0;
    if (container->displays() & 1)
        display = 1;
    else if (container->displays() >> 1 & 1)
        display = 2;
    else if (container->displays() >> 2 & 1)
        display = 4;
    CHBString name;
    if (container->displayVersion(display) > 178)
        name = CHBString(s_prefix) + CHBString(container->displayName(display).c_str());
    else
        name = container->isWideDisplay(display) ? s_wide : s_small;
    m_client = new CSWDLDisplayClient(name, container->isWideDisplay(display));
}
