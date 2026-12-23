/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN16CHBComponentBaseC2Ev=0x08075388 _ZN25CSPHTunerAnnouncementStubC2Ev=0x091bd2f8 _ZN18CAMFMTunerListenerC2Ev=0x0912c7d8 _ZN29CAMFMTunerEngineeringListenerC2Ev=0x0912fff4 _ZN17CDABTunerListenerC2Ev=0x0916b270 _ZN28CDABTunerEngineeringListenerC2Ev=0x0916f870 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN26CTunerAnnouncementPresCtrlC1Ev=0x089ae87c _ZTV26CTunerAnnouncementPresCtrl=0x09712a9c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo constructorTrace __asm__("d_09d08070");
extern const CHBString noStationName __asm__("d_09a6b4c0");
extern const char *dabRoleName __asm__("d_09a50484");
extern const char *fmRoleName __asm__("d_09a50488");
extern const char *noProxyTail __asm__("d_09a5048c");
extern const char *noProxyHead __asm__("d_09a50490");
extern const char noProxyText[] __asm__("s_097134c8");
extern const char noEngineeringProxyText[] __asm__("s_097134d0");

CTunerAnnouncementPresCtrl::CTunerAnnouncementPresCtrl()
    : m_fm(CAMFMTunerProxy::getProxy(fmRoleName)), m_fmEngineering(CAMFMTunerEngineeringProxy::getProxy(fmRoleName)),
      m_dab(CDABTunerProxy::getProxy(dabRoleName)), m_dabEngineering(CDABTunerEngineeringProxy::getProxy(dabRoleName)), m_fmAvailable(0),
      m_dabAvailable(0), m_fmOccupied(0), m_dabOccupied(0), m_dabIsTrafficSource(0), m_dabIsAlarmSource(0), m_fmAnnouncementStatus(0),
      m_fmStationName(noStationName), m_fmFilter(0), m_fmTP(0), m_dabStationName(noStationName), m_dabServiceState(0),
      m_dabAnnouncementStatus(0), m_dabFilter(0), m_dabSupport(0), m_filter(0xffff), m_dabFilterToSend(0), m_fmFilterToSend(0),
      m_dabFilterRetries(0), m_fmFilterRetries(0), m_fmFilterTimer(this), m_dabFilterTimer(this), m_ircStatus(0)
{
    CHBTrace trace(&constructorTrace);
    CTunerAnnouncementPresCtrl *self = this;
    CAMFMTunerListener *listener = self;
    if (m_fm) {
        m_fm->addListener(0xc0000005, listener);
    } else {
        trace.error(noProxyText, noProxyHead, noProxyTail, fmRoleName);
    }
    if (m_fmEngineering) {
        m_fmEngineering->addListener(0xc0000000, this);
        m_fmEngineering->addListener(0xc0000001, this);
        m_fmEngineering->addListener(0xc0000003, this);
        m_fmEngineering->addListener(0xc0000002, this);
        m_fmEngineering->addListener(0xc0000004, this);
    } else {
        trace.error(noEngineeringProxyText, noProxyHead, noProxyTail, fmRoleName);
    }
    if (m_dab) {
        m_dab->addListener(0xc0000001, this);
        m_dab->addListener(0xc0000011, this);
        m_dab->addListener(0xc000000a, this);
    } else {
        trace.error(noProxyText, noProxyHead, noProxyTail, dabRoleName);
    }
    if (m_dabEngineering) {
        m_dabEngineering->addListener(0xc0000000, this);
        m_dabEngineering->addListener(0xc0000001, this);
        m_dabEngineering->addListener(0xc0000002, this);
        m_dabEngineering->addListener(0xc0000003, this);
    } else {
        trace.error(noEngineeringProxyText, noProxyHead, noProxyTail, dabRoleName);
    }
}
