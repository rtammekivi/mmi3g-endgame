/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceNextElem __asm__("d_09d03d90");
extern const char textElements[] __asm__("s_096c9ce8");
extern const char textResetTemperature[] __asm__("s_096c9d10");
extern const char textUnknown[] __asm__("s_096c9d28");
extern const char *const logPrefix __asm__("d_09a50338");
extern const char *const logName __asm__("d_09a50334");

void CIOCPresCtrlLinDevices::processNextQueueElem()
{
    CHBTrace trace(&traceNextElem);
    if (trace.isEnabled(64))
        trace.debug(textElements, logPrefix, logName, m_queue.size());
    if (m_queue.size() == 0) {
        m_busy = 0;
    } else {
        SIOCRequest &request = m_queue.at(0);
        switch (request.m_id) {
        case 1009:
        case 1010:
        case 1011:
        case 1024:
        case 1025:
        case 1026:
            processReadStringLin(0x10000 | request.m_id, 1);
            break;
        case 0:
        case 7:
        case 8:
        case 9:
        case 16:
        case 17:
        case 18:
        case 37:
            processReadBufferLin(0x10000 | request.m_id, 1);
            break;
        case 36:
            trace.info(textResetTemperature, logPrefix);
            processWriteInt(request.key(), request.m_value, 1);
            break;
        default:
            trace.warning(textUnknown, request.m_id);
            startTimer(QUEUE_TIMER, 100);
            break;
        }
        m_queue.remove(0, 0);
    }
}
