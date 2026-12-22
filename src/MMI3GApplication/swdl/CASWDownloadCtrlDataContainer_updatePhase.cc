/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDownloadCtrlDataContainer.h"

extern const char sText[] __asm__("s_095b79f8");
extern const char sText2[] __asm__("s_095b79fc");
extern const char sNeedMuIocBoloMode[] __asm__("s_095b8534");
extern const char sTrue[] __asm__("s_095b79cc");

int CASWDownloadCtrlDataContainer::updatePhase(int device) const
{
    CSwdlLock lock(&containerMutex);
    CSwdlString name = (*m_deviceTable)[device].name();
    CSwdlString value = metaInfo()->value(CSwdlString(sText) + name + CSwdlString(sText2), CSwdlString(sNeedMuIocBoloMode));
    return value == sTrue ? 3 : 2;
}
