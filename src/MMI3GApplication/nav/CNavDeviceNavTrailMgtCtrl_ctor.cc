/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV25CNavDeviceNavTrailMgtCtrl=0x0940d178 _ZN25CNavDeviceNavTrailMgtCtrlC1Ei=0x081c5994 _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN24CSNCNavNavTrailMgtClientC2Ev=0x081dd8d4 _ZN23CNavExDeviceNavTrailMgtC1Ei=0x08e21158 */
#include "CNavDeviceNavTrailMgtCtrl.h"

extern const char proxyName[] __asm__("s_0940d3b8");
extern const unsigned responseUpdateIds[] __asm__("d_0940d1d8");

CNavDeviceNavTrailMgtCtrl::CNavDeviceNavTrailMgtCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavNavTrailMgtProxy(proxyName)), m_device(instance)
{
    for (int i = 0; i < 6; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
