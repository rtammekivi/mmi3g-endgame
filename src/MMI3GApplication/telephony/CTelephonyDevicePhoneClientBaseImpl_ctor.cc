/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListIiEC1Ei=0x080728b0 _ZN8CTelListIiED1Ev=0x080728e0 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN31CTelephonyDevicePhoneClientBaseC2Ei=0x08fe0c70 _ZN31CTelephonyDevicePhoneClientBaseD2Ev=0x08fe0cdc _ZN35CTelephonyDevicePhoneClientBaseImplC1EP15CTelephonyPhonei=0x0899053c _ZN35CTelephonyDevicePhoneClientBaseImplC2EP15CTelephonyPhonei=0x089905dc _ZN35CTelephonyDevicePhoneClientBaseImplD0Ev=0x08990234 _ZN35CTelephonyDevicePhoneClientBaseImplD1Ev=0x08990318 _ZN35CTelephonyDevicePhoneClientBaseImplD2Ev=0x089903e0 _ZTV35CTelephonyDevicePhoneClientBaseImpl=0x096ff520 _ZdlPv=0x0807e414 */

#include "CTelephonyDevicePhoneClientBaseImpl.h"

extern const CHBTraceInfo d_09d06ffc __asm__("d_09d06ffc");
extern const CHBTraceInfo d_09d06ff0 __asm__("d_09d06ff0");

CTelephonyDevicePhoneClientBaseImpl::CTelephonyDevicePhoneClientBaseImpl(CTelephonyPhone *phone, int instance)
    : CTelephonyDevicePhoneClientBase(instance), m_phone(phone), m_retryTimer(0), m_searchTimer(this), m_searchState(0),
      m_pendingSearches(0)
{
    CHBTrace trace(&d_09d06ffc);
}

CTelephonyDevicePhoneClientBaseImpl::~CTelephonyDevicePhoneClientBaseImpl()
{
    CHBTrace trace(&d_09d06ff0);
    detach();
    if (m_retryTimer) {
        m_retryTimer->stop();
        delete m_retryTimer;
        m_retryTimer = 0;
    }
    m_searchTimer.stop();
}
