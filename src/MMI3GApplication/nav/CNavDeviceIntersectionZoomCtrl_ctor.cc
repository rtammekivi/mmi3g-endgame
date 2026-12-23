/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV30CNavDeviceIntersectionZoomCtrl=0x0940ccac _ZN30CNavDeviceIntersectionZoomCtrlC1Ei=0x081c397c _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 _ZN29CSNCNavIntersectionZoomClientC2Ev=0x081dc468 */
#include "CNavDeviceIntersectionZoomCtrl.h"

extern const char proxyName[] __asm__("s_0940ce5c");

CNavDeviceIntersectionZoomCtrl::CNavDeviceIntersectionZoomCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavIntersectionZoomProxy(proxyName))
{
    {
        CZoomStateProperty &property = m_fblock->zoomState();
        CHBLogdevStream state(4);
        state.append(0);
        if (property.setState(state))
            property.send();
    }
    {
        CZoomStateProperty &property = m_fblock->zoomState();
        CHBLogdevStream state(4);
        state.append(0);
        if (property.setState(state))
            property.send();
        while (0) {
        }
    }
    m_proxy->registerUpdate(0xc0000000, this);
    m_proxy->registerUpdate(0xc0000001, this);
    m_proxy->registerUpdate(0x80000000, this);
    m_proxy->registerUpdate(0x80000001, this);
    m_proxy->registerUpdate(0x80000002, this);
}
