/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV25CGTelNotificationsHandler=0x0950b36c _ZN25CGTelNotificationsHandlerC1EP20CTelephonyStubAccessP22CTelephoneFblockAccess=0x084155b0 */
#include "CGTelNotificationsHandler.h"

extern const NotificationAction setInitial __asm__("d_0950b3ac");
extern const NotificationAction clearInitial __asm__("d_0950b3b4");
extern const NotificationAction setValidPhone __asm__("d_0950b3bc");
extern const NotificationAction clearValidPhone __asm__("d_0950b3c4");
extern const NotificationAction setPhoneAttached __asm__("d_0950b3cc");
extern const NotificationAction clearPhoneAttached __asm__("d_0950b3d4");
extern const NotificationAction setPowerOn __asm__("d_0950b3dc");
extern const NotificationAction clearPowerOn __asm__("d_0950b3e4");
extern const NotificationAction setNoLock __asm__("d_0950b3ec");
extern const NotificationAction clearNoLock __asm__("d_0950b3f4");

CGTelNotificationsHandler::CGTelNotificationsHandler(CTelephonyStubAccess *stub, CTelephoneFblockAccess *phone)
    : m_level(0)
{
    m_phone = phone;
    m_set[1] = setInitial;
    m_stub = stub;
    m_clear[1] = clearInitial;
    m_set[2] = setValidPhone;
    m_clear[2] = clearValidPhone;
    m_set[3] = setPhoneAttached;
    m_clear[3] = clearPhoneAttached;
    m_set[4] = setPowerOn;
    m_clear[4] = clearPowerOn;
    m_set[5] = setNoLock;
    m_clear[5] = clearNoLock;
}
