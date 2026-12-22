/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN14CHBServiceBaseC2Ev=0x08075388 _ZN17CSPSwdlClientStubC2Ev=0x086bf72c _ZN8CSWDLIocC1Ev=0x086afb48 _ZTV8CSWDLIoc=0x095c4058 _ZN14CSWDLIocClientC1ERK9CSWStringii=0x086d5e60 */
#include "CSWDLIoc.h"
#include "CASWDownloadCtrlDataContainerCore.h"

extern const char s_name[] __asm__("s_095c4090");
extern const char s_variant[] __asm__("s_095c4098");
extern const char s_plus[] __asm__("d_095c40a0");

CSWDLIoc::CSWDLIoc()
{
    m_client = 0;
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWString name(s_name);
    if (container->notifier()->variant() == s_variant)
        name.append(CSWString(s_plus));
    int hwVersion = container->iocHwVersion();
    int swVersion = container->iocSwVersion();
    m_client = new CSWDLIocClient(name, hwVersion, swVersion);
    container->setIocName(name);
}
