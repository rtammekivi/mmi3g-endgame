/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CVideoChannel.h"

extern const char msgSetVideoWatchdog[] __asm__("s_095178e4");
extern const char msgNoActiveConnection[] __asm__("s_09517914");
extern const char msgNoControl[] __asm__("s_09517954");

int CVideoChannel::setVideoWatchdog(int enable)
{
    CHBTrace trace(&traceVideoChannel);
    trace.info(msgSetVideoWatchdog, enable);
    int result = 0;
    int error = 1;
    if (m_control) {
        if (m_active) {
            if (enable)
                result = m_control->enableWatchdog(m_active);
            else
                result = m_control->disableWatchdog(m_active);
            if (result)
                error = 0;
            else
                error = 5;
        } else {
            error = 6;
            trace.error(msgNoActiveConnection);
        }
    } else {
        error = 1;
        trace.error(msgNoControl);
    }
    if (m_active) {
        if (error) {
            m_active->errorFeature(FEATURE_WATCHDOG, error);
            result = 0;
        } else {
            result = 1;
        }
    }
    return result;
}
