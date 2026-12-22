/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV29CNavDeviceMapRouteDisplayCtrl=0x0940da04 _ZN29CNavDeviceMapRouteDisplayCtrlC1Ei=0x081c7fdc _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN28CSNCNavMapRouteDisplayClientC2Ev=0x081dade0 _ZN27CNavExDeviceMapRouteDisplayC1Ei=0x08e24a58 _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 */
#include "CNavDeviceMapRouteDisplayCtrl.h"

extern const char proxyName[] __asm__("s_0940dafc");

CNavDeviceMapRouteDisplayCtrl::CNavDeviceMapRouteDisplayCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavMapRouteDisplayProxy(proxyName)), m_device(instance)
{
    {
        CHBLogdevStream segments(4);
        segments.append(0);
        m_device.responseMRD_SegmentChanged(segments);
    }
    m_proxy->registerUpdate(0xc0000000, this);
    m_proxy->registerUpdate(0x80000001, this);
    m_proxy->registerUpdate(0x80000000, this);
}
