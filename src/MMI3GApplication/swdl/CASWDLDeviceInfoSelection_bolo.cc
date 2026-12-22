/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-cse-follow-jumps -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 */
#include "CASWDLDeviceInfoSelection.h"

extern const char sEmpty[] __asm__("s_095b2150");

void CASWDLDeviceInfoSelection::requestIsNoExclusiveBoloUpdate()
{
    if (m_module.isEmpty())
        m_info->m_stub.responseIsNoExclusiveBoloUpdate(dataContainer->isNoExclusiveBoloUpdate(CSwdlString(sEmpty)));
    else
        m_info->m_stub.responseIsNoExclusiveBoloUpdate(0);
}
