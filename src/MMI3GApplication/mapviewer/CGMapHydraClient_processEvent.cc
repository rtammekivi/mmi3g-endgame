/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMapHydraClient.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGMapHydraClient_cpp[] __asm__("s_09a135b8");
extern const char s_creationFailed[] __asm__("s_09a135d0");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d8ac44");

void CGMapHydraClient::processEvent(const CGMapHydraEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    int thread = hbThreadId();
    if (m_thread != thread)
        hbAssertFailed(47, s_CGMapHydraClient_cpp);
    if (event->m_event == 0x80000000) {
        switch (event->m_type) {
        case 512:
            m_state = 1;
            sendRequests();
            break;
        case 513:
        case 516:
        case 517:
            trace.error(s_creationFailed);
            disconnect();
            connect();
            break;
        default:
            hbAssertFailed(66, s_CGMapHydraClient_cpp);
            break;
        }
    } else {
        hbAssertFailed(71, s_CGMapHydraClient_cpp);
    }
}
