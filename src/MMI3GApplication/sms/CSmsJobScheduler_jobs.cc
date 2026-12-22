/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CSmsDeviceController.h"

extern const CHBTraceInfo traceJobScheduler __asm__("d_09d05f58");
extern const char msgNoJob[] __asm__("s_096f083c");
extern const char msgWrongJob[] __asm__("s_096f0850");

CSmsJob *CSmsJobScheduler::sendJob()
{
    CHBTrace trace(&traceJobScheduler);
    CSmsJob *job = 0;
    if (!m_controller->fsm()->job()) {
        trace.error(msgNoJob);
    } else {
        CSmsJob *current = m_controller->fsm()->job();
        if (current->type() != 1) {
            trace.error(msgWrongJob);
            m_controller->fsm()->abort(5);
        } else {
            job = current;
        }
    }
    return job;
}
