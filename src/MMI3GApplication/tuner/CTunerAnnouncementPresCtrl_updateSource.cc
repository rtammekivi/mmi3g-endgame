/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo d_09d07f68 __asm__("d_09d07f68");
extern const char s_09713230[] __asm__("s_09713230");
extern const char s_09713248[] __asm__("s_09713248");
extern const char s_0971327c[] __asm__("s_0971327c");
extern const char s_097132a8[] __asm__("s_097132a8");
extern const char s_097132c8[] __asm__("s_097132c8");
extern const char s_097132e8[] __asm__("s_097132e8");
extern const char s_09713310[] __asm__("s_09713310");
extern const char s_09713330[] __asm__("s_09713330");
extern const char s_0971334c[] __asm__("s_0971334c");

void CTunerAnnouncementPresCtrl::updateSource()
{
    CHBTrace trace(&d_09d07f68);
    if (trace.isEnabled(64))
        trace.debug(s_09713230, m_dabAvailable ? emptyText : notText, dabServiceStateName(m_dabServiceState));
    if (m_filter != 0xffff) {
        if (m_dabAvailable == 1 && (m_dabServiceState == 2 || m_dabServiceState == 3 || m_dabServiceState == 4)) {
            trace.info(s_09713248, m_fmAvailable ? emptyText : notText, m_fmTP ? emptyText : notText,
                !(m_filter & 1) ? notText : emptyText);
            trace.info(s_0971327c, (m_dabSupport & 2) > 0 ? emptyText : notText, (m_filter & 8) > 0 ? emptyText : notText);
            if ((m_dabSupport & 2) > 0 && (m_filter & 8) > 0
                && ((m_dabOccupied == 1 && !m_fmOccupied) || !(m_filter & 1) || !m_fmAvailable || !m_fmTP)) {
                trace.info(s_097132a8);
                m_dabIsTrafficSource = 1;
            } else {
                trace.info(s_097132c8);
                m_dabIsTrafficSource = 0;
            }
            trace.info(s_097132e8, (m_dabSupport & 1) > 0 ? emptyText : notText, (m_filter & 4) > 0 ? emptyText : notText);
            if ((m_dabSupport & 1) > 0 && (m_filter & 4) > 0
                && ((m_dabOccupied == 1 && !m_fmOccupied) || !(m_filter & 2) || !m_fmAvailable || !m_fmTP)) {
                trace.info(s_09713310);
                m_dabIsAlarmSource = 1;
            } else {
                trace.info(s_09713330);
                m_dabIsAlarmSource = 0;
            }
        } else {
            trace.info(s_0971334c);
            m_dabIsTrafficSource = 0;
            m_dabIsAlarmSource = 0;
        }
    }
    updateStatus();
    sendFilter();
}
