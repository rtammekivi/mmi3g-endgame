/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CVideoValueC1Ev=0x0807dd08 _ZN11CVideoValueC1ERKS_=0x0807d454 _ZN11CVideoValueD1Ev=0x0807d524 _ZN19CVideoWatchdogTableC1Ev=0x084331c0 _ZN19CVideoWatchdogTableD1Ev=0x08431658 */
#include "CVideoConnection.h"

extern const char msgSetWatchdogDone[] __asm__("s_09517070");
extern const char msgSetWatchdogFailed[] __asm__("s_095170bc");
extern const char msgSetWatchdogNoPersistency[] __asm__("s_09517104");

void CVideoConnection::setVideoWatchdog(const CVideoWatchdog &watchdog)
{
    CHBTrace trace(&traceVideoConnection);
    if (m_persistency) {
        CVideoWatchdogTable table;
        table = getVideoWatchdogTable();
        storeVideoWatchdog(table, watchdog);
        CVideoValue stored;
        writeTable(table, stored.stream());
        if (m_persistency->set(m_source, m_sink, FEATURE_WATCHDOG, stored)) {
            trace.info(msgSetWatchdogDone, m_source, m_sink, watchdogName(watchdog));
            applyProperty(FEATURE_WATCHDOG);
        } else {
            trace.error(msgSetWatchdogFailed, m_source, m_sink, watchdogName(watchdog));
        }
    } else {
        trace.error(msgSetWatchdogNoPersistency);
    }
}
