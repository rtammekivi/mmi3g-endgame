/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTelNotificationsHandler.h"

extern const CHBTraceInfo traceTelNotificationsHandler __asm__("d_09cdb4dc");
extern const char sourceFileTelNotificationsHandler[] __asm__("s_0950b48c");
extern const char msgChangeLevel[] __asm__("s_0950b448");
extern const char msgSetLevel[] __asm__("s_0950b470");
extern const char msgNothingToClear[] __asm__("s_0950b4ac");
extern const char msgClearLevel[] __asm__("s_0950b4dc");
extern const char msgLevelUnchanged[] __asm__("s_0950b4fc");

void CGTelNotificationsHandler::setLevel(int level)
{
    CHBTrace trace(&traceTelNotificationsHandler);
    unsigned short oldLevel = m_level;
    unsigned short newLevel = level;
    trace.info(msgChangeLevel, levelName(oldLevel).c_str(), levelName(newLevel).c_str());
    if (oldLevel < newLevel) {
        for (unsigned short i = oldLevel + 1; i <= newLevel; i++) {
            trace.info(msgSetLevel, levelName(i).c_str());
            if (!m_set[i].m_function) {
                hbAssertFailed(73, sourceFileTelNotificationsHandler);
            } else {
                NotificationFunction action = (m_set[i].m_function & 1) ? virtualAction(m_set[i].m_function, m_set[i].m_offset) : (NotificationFunction)m_set[i].m_function;
                action((char *)this + m_set[i].m_offset);
            }
        }
    } else if (oldLevel > newLevel) {
        if (newLevel == 0) {
            trace.warning(msgNothingToClear);
        } else {
            for (unsigned short i = oldLevel; i > newLevel; i--) {
                trace.info(msgClearLevel, levelName(i).c_str());
                if (!m_clear[i].m_function) {
                    hbAssertFailed(94, sourceFileTelNotificationsHandler);
                } else {
                    NotificationFunction action = (m_clear[i].m_function & 1) ? virtualAction(m_clear[i].m_function, m_clear[i].m_offset) : (NotificationFunction)m_clear[i].m_function;
                    action((char *)this + m_clear[i].m_offset);
                }
            }
        }
    } else {
        trace.warning(msgLevelUnchanged);
    }
    m_level = level;
}
