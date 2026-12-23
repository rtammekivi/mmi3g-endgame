/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSurfaceData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d8ab90");
extern const char textUnknownEvent[] __asm__("s_09a12e14");
extern const char textInvalidResult[] __asm__("s_09a12e40");
extern const char textUnknownType[] __asm__("s_09a12e78");

void CGSurfaceData::processEvent(const CGSurfaceHydraEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    CGMutexLock lock(&m_mutex);
    stopTimer();
    freeObsoleteAccessors();
    switch (event->m_type) {
    case 0x200:
    case 0x202:
        switch (event->m_event) {
        case 0xc0000000:
            processLayerUpdate();
            break;
        case 0x80000003:
            processContainersInArea();
            break;
        default:
            trace.error(textUnknownEvent, event->m_event);
            break;
        }
        break;
    case 0x201:
        trace.error(textInvalidResult, event->m_type, event->m_event);
        break;
    default:
        trace.error(textUnknownType, event->m_type, event->m_event);
        break;
    }
}
