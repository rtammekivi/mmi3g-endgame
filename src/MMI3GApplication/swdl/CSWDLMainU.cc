/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN14CHBServiceBaseC2Ev=0x08075388 _ZN17CSPSwdlClientStubC2Ev=0x086bf72c _ZN10CSWDLMainUC1Ei=0x086ab5ec _ZTV10CSWDLMainU=0x095c2734 _ZN16CSWDLMainUClientC1EiRK9CHBString=0x086d4884 */
#include "CSWDLMainU.h"
#include "CASWDownloadCtrlDataContainerCore.h"

CSWDLMainU::CSWDLMainU(int mode)
{
    m_client = new CSWDLMainUClient(mode, CHBString(swdlContainer()->notifier()->mainUnit().c_str()));
}
