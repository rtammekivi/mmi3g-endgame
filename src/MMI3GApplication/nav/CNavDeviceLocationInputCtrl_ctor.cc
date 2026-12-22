/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV27CNavDeviceLocationInputCtrl=0x0940c65c _ZN27CNavDeviceLocationInputCtrlC1Ei=0x081c2dd4 _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN26CSNCNavLocationInputClientC2Ev=0x081d90c0 _ZN25CNavExDeviceLocationInputC1Ei=0x08e2622c _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN19CValueListGetStatusC1Ev=0x081d7c70 _ZN19CValueListGetStatusD1Ev=0x081d7c58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavDeviceLocationInputCtrl.h"

extern const char proxyName[] __asm__("s_0940cb88");
extern const char loggerName[] __asm__("s_0940cb9c");
extern const unsigned notificationUpdateIds[] __asm__("d_0940c6f4");
extern const unsigned responseUpdateIds[] __asm__("d_0940c6bc");

static inline void responseValueListStatus(CNavExDeviceLocationInput &device, const int &state, const int &type, const int &list, int count, const int &flags)
{
    device.responseValueListStatus(state, type, list, count, flags);
}

CNavDeviceLocationInputCtrl::CNavDeviceLocationInputCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavLocationInputProxy(proxyName)), m_device(instance), m_log(loggerName, 117)
{
    {
        CValueListGetStatus status;
        responseValueListStatus(m_device, status.m_state, status.m_type, status.m_list, status.m_count, status.m_flags);
    }
    for (int i = 0; i < 2; i++)
        m_proxy->registerUpdate(notificationUpdateIds[i], this);
    for (int i = 0; i < 14; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
