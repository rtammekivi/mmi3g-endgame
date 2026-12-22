/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo d_09d07fc8 __asm__("d_09d07fc8");
extern const char s_097133a4[] __asm__("s_097133a4");
extern const CHBTraceInfo d_09d07fbc __asm__("d_09d07fbc");
extern const char s_09713480[] __asm__("s_09713480");
extern const CHBTraceInfo d_09d07fa4 __asm__("d_09d07fa4");
extern const char s_09713384[] __asm__("s_09713384");
extern const CHBTraceInfo d_09d07f80 __asm__("d_09d07f80");
extern const char s_09713374[] __asm__("s_09713374");
extern const CHBTraceInfo d_09d07f98 __asm__("d_09d07f98");
extern const char s_09713438[] __asm__("s_09713438");
extern const CHBTraceInfo d_09d07f8c __asm__("d_09d07f8c");
extern const char s_09712f80[] __asm__("s_09712f80");
extern const char s_09712fa8[] __asm__("s_09712fa8");
extern const char s_09712fc4[] __asm__("s_09712fc4");
extern const CHBTraceInfo d_09d08040 __asm__("d_09d08040");
extern const char s_09713450[] __asm__("s_09713450");
extern const CHBTraceInfo d_09d0804c __asm__("d_09d0804c");
extern const char s_09713498[] __asm__("s_09713498");

void CTunerAnnouncementPresCtrl::processDABStatusDetectedDevice()
{
    CHBTrace trace(&d_09d07fc8);
    if (m_dab) {
        m_dabAvailable = m_dab->getDetectedDevice() == 3;
        trace.info(s_097133a4, m_dabAvailable ? emptyText : notText);
        updateSource();
        updateAvailability();
    }
}

void CTunerAnnouncementPresCtrl::processDABStatusSelectedService()
{
    CHBTrace trace(&d_09d07fbc);
    if (m_dab) {
        m_dabStationName = m_dab->getSelectedService().m_name;
        trimString(m_dabStationName);
        if (trace.isEnabled(64))
            trace.debug(s_09713480, m_dabStationName.c_str());
        updateStationName();
    }
}

void CTunerAnnouncementPresCtrl::processDABEngineeringStatusOccupied()
{
    CHBTrace trace(&d_09d07fa4);
    if (m_dabEngineering) {
        m_dabOccupied = m_dabEngineering->getOccupied();
        trace.info(s_09713384, m_dabOccupied ? emptyText : notText);
        updateSource();
    }
}

void CTunerAnnouncementPresCtrl::processDABEngineeringStatusAnnouncementSupport()
{
    CHBTrace trace(&d_09d07f80);
    if (m_dabEngineering) {
        m_dabSupport = m_dabEngineering->getAnnouncementSupport();
        trace.info(s_09713374, m_dabSupport);
        updateSource();
        updateAvailability();
    }
}

void CTunerAnnouncementPresCtrl::processDABEngineeringStatusAnnouncementStatus()
{
    CHBTrace trace(&d_09d07f98);
    if (m_dabEngineering) {
        m_dabAnnouncementStatus = m_dabEngineering->getAnnouncementStatus();
        if (trace.isEnabled(64))
            trace.debug(s_09713438, dabAnnouncementName(m_dabAnnouncementStatus));
        updateStatus();
    }
}

void CTunerAnnouncementPresCtrl::processDABEngineeringStatusAnnouncementFilter()
{
    CHBTrace trace(&d_09d07f8c);
    if (m_dabEngineering) {
        m_dabFilter = m_dabEngineering->getAnnouncementFilter();
        if (m_filter != 0xffff) {
            trace.info(s_09712f80, m_dabFilter, m_dabFilterToSend);
            if (m_dabFilterToSend != m_dabFilter && m_dabFilterRetries <= 4) {
                if (!m_dabFilterTimer.isRunning()) {
                    trace.warning(s_09712fa8);
                    m_dabFilterRetries++;
                    sendFilter();
                }
            } else {
                trace.info(s_09712fc4);
                m_dabFilterTimer.stop();
                m_dabFilterRetries = 0;
            }
        }
    }
}

void CTunerAnnouncementPresCtrl::processDABEngineeringNotificationEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d08040);
    switch (event.m_id) {
    case 0xc0000001:
        processDABEngineeringStatusAnnouncementStatus();
        break;
    case 0xc0000000:
        processDABEngineeringStatusAnnouncementFilter();
        break;
    case 0xc0000002:
        processDABEngineeringStatusAnnouncementSupport();
        break;
    case 0xc0000003:
        processDABEngineeringStatusOccupied();
        break;
    default:
        trace.warning(s_09713450, unknownEventText);
        break;
    }
}

void CTunerAnnouncementPresCtrl::processDABNotificationEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d0804c);
    switch (event.m_id) {
    case 0xc0000011:
        processDABStatusDetectedDevice();
        break;
    case 0xc0000001:
        processDABStatusSelectedService();
        break;
    case 0xc000000a:
        processDABStatusServiceState();
        break;
    default:
        trace.warning(s_09713498, unknownEventText);
        break;
    }
}
