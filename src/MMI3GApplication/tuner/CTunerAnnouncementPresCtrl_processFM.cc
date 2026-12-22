/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo d_09d08010 __asm__("d_09d08010");
extern const char s_097133ec[] __asm__("s_097133ec");
extern const CHBTraceInfo d_09d07fd4 __asm__("d_09d07fd4");
extern const char s_097133bc[] __asm__("s_097133bc");
extern const CHBTraceInfo d_09d08004 __asm__("d_09d08004");
extern const char s_097133d4[] __asm__("s_097133d4");
extern const CHBTraceInfo d_09d07ff8 __asm__("d_09d07ff8");
extern const char s_09713464[] __asm__("s_09713464");
extern const CHBTraceInfo d_09d07fec __asm__("d_09d07fec");
extern const char s_097134a0[] __asm__("s_097134a0");
extern const CHBTraceInfo d_09d07fe0 __asm__("d_09d07fe0");
extern const char s_09712fdc[] __asm__("s_09712fdc");
extern const char s_0971300c[] __asm__("s_0971300c");
extern const char s_09713040[] __asm__("s_09713040");
extern const char s_09713054[] __asm__("s_09713054");
extern const CHBTraceInfo d_09d08064 __asm__("d_09d08064");
extern const char s_09713404[] __asm__("s_09713404");
extern const CHBTraceInfo d_09d08058 __asm__("d_09d08058");
extern const char s_097134b4[] __asm__("s_097134b4");

void CTunerAnnouncementPresCtrl::processFMStatusDetectedDevice()
{
    CHBTrace trace(&d_09d08010);
    if (m_fm) {
        m_fmAvailable = m_fm->getDetectedDevice() == 3;
        trace.info(s_097133ec, m_fmAvailable ? emptyText : notText);
        updateSource();
        updateAvailability();
    }
}

void CTunerAnnouncementPresCtrl::processFMEngineeringStatusTP()
{
    CHBTrace trace(&d_09d07fd4);
    if (m_fmEngineering) {
        m_fmTP = m_fmEngineering->getTP();
        trace.info(s_097133bc, m_fmTP ? emptyText : notText);
        updateSource();
        updateAvailability();
    }
}

void CTunerAnnouncementPresCtrl::processFMEngineeringStatusOccupied()
{
    CHBTrace trace(&d_09d08004);
    if (m_fmEngineering) {
        m_fmOccupied = m_fmEngineering->getOccupied();
        trace.info(s_097133d4, m_fmOccupied ? emptyText : notText);
        updateSource();
    }
}

void CTunerAnnouncementPresCtrl::processFMEngineeringStatusAnnouncementStatus()
{
    CHBTrace trace(&d_09d07ff8);
    if (m_fmEngineering) {
        m_fmAnnouncementStatus = m_fmEngineering->getAnnouncementStatus();
        if (trace.isEnabled(64))
            trace.debug(s_09713464, fmAnnouncementName(m_fmAnnouncementStatus));
        updateStatus();
    }
}

void CTunerAnnouncementPresCtrl::processFMEngineeringStatusAnnouncementStationName()
{
    CHBTrace trace(&d_09d07fec);
    if (m_fmEngineering) {
        m_fmStationName = m_fmEngineering->getAnnouncementStationName();
        trimString(m_fmStationName);
        if (trace.isEnabled(64))
            trace.debug(s_097134a0, m_fmStationName.c_str());
        updateStationName();
    }
}

void CTunerAnnouncementPresCtrl::processFMEngineeringStatusAnnouncementSwitchStatus()
{
    CHBTrace trace(&d_09d07fe0);
    if (m_fmEngineering) {
        m_fmFilter = m_fmEngineering->getAnnouncementSwitchStatus();
        if (m_filter != 0xffff) {
            trace.info(s_09712fdc, !(m_fmFilter & 1) ? onText : offText, !(m_fmFilterToSend & 1) ? onText : offText);
            trace.info(s_0971300c, !(m_fmFilter & 2) ? onText : offText, !(m_fmFilterToSend & 2) ? onText : offText);
            if (m_fmFilterToSend != m_fmFilter && m_fmFilterRetries <= 4) {
                if (!m_fmFilterTimer.isRunning()) {
                    trace.warning(s_09713040);
                    m_fmFilterRetries++;
                    sendFilter();
                }
            } else {
                trace.info(s_09713054);
                m_fmFilterTimer.stop();
                m_fmFilterRetries = 0;
            }
        }
    }
}

void CTunerAnnouncementPresCtrl::processFMNotificationEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d08064);
    switch (event.m_id) {
    case 0xc0000005:
        processFMStatusDetectedDevice();
        break;
    default:
        trace.warning(s_09713404, unknownEventText);
        break;
    }
}

void CTunerAnnouncementPresCtrl::processFMEngineeringNotificationEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d08058);
    switch (event.m_id) {
    case 0xc0000000:
        processFMEngineeringStatusAnnouncementStatus();
        break;
    case 0xc0000001:
        processFMEngineeringStatusAnnouncementStationName();
        break;
    case 0xc0000003:
        processFMEngineeringStatusTP();
        break;
    case 0xc0000002:
        processFMEngineeringStatusAnnouncementSwitchStatus();
        break;
    case 0xc0000004:
        processFMEngineeringStatusOccupied();
        break;
    default:
        trace.warning(s_097134b4, unknownEventText);
        break;
    }
}
