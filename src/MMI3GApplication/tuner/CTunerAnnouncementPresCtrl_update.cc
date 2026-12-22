/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo d_09d07f44 __asm__("d_09d07f44");
extern const char s_09712c9c[] __asm__("s_09712c9c");
extern const CHBTraceInfo d_09d07f5c __asm__("d_09d07f5c");
extern const char s_09713214[] __asm__("s_09713214");
extern const CHBTraceInfo d_09d08034 __asm__("d_09d08034");
extern const char s_09713068[] __asm__("s_09713068");
extern const char s_097130ac[] __asm__("s_097130ac");
extern const char s_097130c8[] __asm__("s_097130c8");
extern int lastStatus __asm__("d_09a50498");

void CTunerAnnouncementPresCtrl::updateAvailability()
{
    CHBTrace trace(&d_09d07f44);
    unsigned short mask = 0;
    if (m_fmAvailable == 1 && m_fmTP == 1)
        mask = 3;
    if (m_dabAvailable == 1 && m_dabServiceState == 4) {
        if ((m_dabSupport & 2) > 0)
            mask |= 8;
        if ((m_dabSupport & 1) > 0)
            mask |= 4;
        if ((m_dabSupport & 4) > 0)
            mask |= 16;
        if ((m_dabSupport & 8) > 0)
            mask |= 32;
        if ((m_dabSupport & 16) > 0)
            mask |= 64;
        if ((m_dabSupport & 32) > 0)
            mask |= 128;
        if ((m_dabSupport & 64) > 0)
            mask |= 256;
        if ((m_dabSupport & 128) > 0)
            mask |= 512;
        if ((m_dabSupport & 256) > 0)
            mask |= 1024;
        if ((m_dabSupport & 512) > 0)
            mask |= 2048;
        if ((m_dabSupport & 1024) > 0)
            mask |= 4096;
    }
    trace.info(s_09712c9c, mask);
    CSPHTunerAnnouncementStub *stub = this;
    stub->updateAvailability(mask);
}

void CTunerAnnouncementPresCtrl::updateStatus()
{
    CHBTrace trace(&d_09d07f5c);
    int status = 14;
    if (m_fmAnnouncementStatus == 3)
        status = 2;
    else if (m_dabAnnouncementStatus == 2)
        status = 3;
    else if (m_fmAnnouncementStatus == 2 && !m_dabIsTrafficSource)
        status = 1;
    else if (m_dabAnnouncementStatus == 3 && (m_dabIsTrafficSource == 1 || m_filter == 0xffff))
        status = 4;
    else {
        switch (m_dabAnnouncementStatus) {
        case 4:
            status = 5;
            break;
        case 5:
            status = 6;
            break;
        case 6:
            status = 7;
            break;
        case 7:
            status = 8;
            break;
        case 8:
            status = 9;
            break;
        case 9:
            status = 10;
            break;
        case 10:
            status = 11;
            break;
        case 11:
            status = 12;
            break;
        case 12:
            status = 13;
            break;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(s_09713214, announcementStatusName(status));
    CSPHTunerAnnouncementStub *stub = this;
    stub->updateStatus(status);
    if (lastStatus != status) {
        lastStatus = status;
        m_ircStatus = status;
    }
    updateStationName();
}

void CTunerAnnouncementPresCtrl::processTimerEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d08034);
    if (isTimerEvent(event.m_timerId, m_fmFilterTimer)) {
        trace.info(s_09713068, m_fmFilterToSend, m_fmFilter);
        m_fmFilterTimer.stop();
        if (m_fmFilterToSend != m_fmFilter) {
            trace.info(s_097130ac);
            sendFilter();
        }
    } else if (isTimerEvent(event.m_timerId, m_dabFilterTimer)) {
        trace.info(s_097130c8, m_dabFilterToSend, m_dabFilter);
        m_dabFilterTimer.stop();
        if (m_dabFilterToSend != m_dabFilter) {
            trace.info(s_097130ac);
            sendFilter();
        }
    }
}
