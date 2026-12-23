/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CInfotainmentRecorderPresCtrl.h"

extern const CHBTraceInfo traceProcessCarKombiEvent __asm__("d_09d0180c");
extern const char textValid[] __asm__("s_096a4ff8");
extern const char textInvalid[] __asm__("s_096a5000");
extern const char textClockTime[] __asm__("s_096a5008");
extern const char textClockDate[] __asm__("s_096a5040");
extern const char textUnknownCarKombi[] __asm__("s_096a5078");
extern const char textStartupTime[] __asm__("s_096a509c");
extern const char textStartupLogged[] __asm__("s_096a50c8");

void CInfotainmentRecorderPresCtrl::processCarKombiEvent(const CEventMessage *msg)
{
    CHBTrace trace(&traceProcessCarKombiEvent);
    switch (msg->m_id) {
    case 0xc0000003: {
        int validity;
        const SClockTime &time = m_carKombi->getTime(validity);
        m_timeValid = validity == 2;
        if (m_timeValid) {
            m_hour = time.hour;
            m_minute = time.minute;
            m_second = time.second;
        }
        trace.info(textClockTime, m_timeValid ? textValid : textInvalid);
        break;
    }
    case 0xc0000002: {
        int validity;
        const SClockDate &date = m_carKombi->getDate(validity);
        m_dateValid = validity == 2;
        if (m_dateValid) {
            m_year = date.year + 2000;
            m_month = date.month;
            m_day = date.day;
        }
        trace.info(textClockDate, m_dateValid ? textValid : textInvalid);
        break;
    }
    default:
        trace.error(textUnknownCarKombi, msg->m_id);
        return;
    }
    if (m_dateValid && m_timeValid && m_serialRead && m_identRead) {
        trace.info(textStartupTime, m_year, m_month, m_day, m_hour, m_minute, m_second);
        if (m_recorderReady) {
            char serial[SERIAL_LENGTH];
            for (int i = 0; i < m_serial.size() && i < SERIAL_LENGTH; i++)
                serial[i] = m_serial.at(i);
            logStartup(m_year, m_month, m_day, m_hour, m_minute, m_second, m_ident.text(), serial, 0, 0);
            m_carKombi->removeClient(this);
            trace.info(textStartupLogged);
        }
    }
}
