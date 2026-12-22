/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV25CNavDevicePositioningCtrl=0x0940c3a4 _ZN25CNavDevicePositioningCtrlC1Ei=0x081c13d4 _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN24CSNCNavPositioningClientC2Ev=0x081d6d94 _ZN23CNavExDevicePositioningC1Ei=0x08e245c4 _ZN12CNavPositionC1Ev=0x08e388b8 _ZN12CNavPositionD1Ev=0x08e38900 */
#include "CNavDevicePositioningCtrl.h"

extern const char proxyName[] __asm__("s_0940c590");
extern const unsigned notificationUpdateIds[] __asm__("d_0940c414");
extern const unsigned responseUpdateIds[] __asm__("d_0940c404");

CNavDevicePositioningCtrl::CNavDevicePositioningCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavPositioningProxy(proxyName)), m_device(instance)
{
    m_device.responsePositionInfo(CNavPosition());
    for (int i = 0; i < 9; i++)
        m_proxy->registerUpdate(notificationUpdateIds[i], this);
    for (int i = 0; i < 4; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
