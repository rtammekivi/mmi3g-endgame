/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN14CHBServiceBaseC2Ev=0x08075388 _ZN17CSPSwdlClientStubC2Ev=0x086bf72c _ZN9CSWDLInicC1Ev=0x086a9e90 _ZTV9CSWDLInic=0x095c1f24 _ZN15CSWDLInicClientC1Eb=0x086d1700 _ZN15CSWDLInicClientC1Ei=0x086d1700 */
#include "CSWDLInic.h"
#include "CASWDownloadCtrlDataContainerCore.h"

CSWDLInic::CSWDLInic()
{
    m_client = new CSWDLInicClient(swdlContainer()->isNetworkPresent());
}
