/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CHBMostOutMessageC1Ev=0x0808cd14 _ZN17CHBMostOutMessageD1Ev=0x0808cdc0 __movstrSI12_i4=0x0804d180 */
#include "CHBMostOverIPEvent.h"

void CHBMostOverIPEvent::set(const CMoipDeviceId &deviceId)
{
    m_type = DEVICE_ID;
    m_deviceId.deviceId = deviceId.deviceId;
    m_message.assign(CHBMostOutMessage());
}

void CHBMostOverIPEvent::set(const CMoipRegistration &registration)
{
    m_type = REGISTRATION;
    m_registration = registration;
    m_message.assign(CHBMostOutMessage());
}
