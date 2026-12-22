/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CWatchdogObserver.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceError __asm__("d_09ce0124");
extern const CHBTraceInfo traceWarning __asm__("d_09ce0130");
extern const char s_error[] __asm__("s_0955b478");
extern const char s_errorThread[] __asm__("s_0955b48c");
extern const char s_warning[] __asm__("s_0955b4b8");
extern const char s_warningThread[] __asm__("s_0955b4d0");

void CWatchdogObserver::onError(const CThreadIdList &threads)
{
    CHBTrace trace(&traceError);
    trace.error(s_error);
    for (int i = 0; i < threads.count(); i++) {
        SThreadInfo info = threadInfo(threads.at(i));
        trace.error(s_errorThread, info.m_name, info.m_tid, info.m_processName);
    }
    m_errors++;
}

void CWatchdogObserver::onWarning(const CThreadIdList &threads)
{
    CHBTrace trace(&traceWarning);
    trace.warning(s_warning);
    for (int i = 0; i < threads.count(); i++) {
        SThreadInfo info = threadInfo(threads.at(i));
        trace.warning(s_warningThread, info.m_name, info.m_tid, info.m_processName);
    }
}
