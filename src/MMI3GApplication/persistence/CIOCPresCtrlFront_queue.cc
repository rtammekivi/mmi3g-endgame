/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceNextElem __asm__("d_09d03700");
extern const char textNothing[] __asm__("s_096bf6e0");
extern const char textUnknown[] __asm__("s_096bf70c");

void CIOCPresCtrlFront::processNextQueueElem()
{
    CHBTrace trace(&traceNextElem);
    if (m_queue.size() == 0) {
        trace.info(textNothing);
        m_busy = 0;
    } else {
        SIOCRequest &request = m_queue.at(0);
        switch (request.m_type) {
        case WRITE_REQUEST:
            switch (request.m_id) {
            case 13:
            case 14:
                processWriteInt(request.key(), request.m_value, 1);
                break;
            default:
                trace.warning(textUnknown, request.m_id);
                break;
            }
            break;
        case READ_REQUEST:
            switch (request.m_id) {
            case 1:
            case 2:
            case 12:
            case 62:
                processReadInt(request.key(), 1);
                break;
            case 7:
            case 8:
            case 15:
            case 63:
            case 69:
                processReadBuffer(request.key(), 1);
                break;
            case 6:
                processReadString(request.key(), 1);
                break;
            default:
                trace.warning(textUnknown, request.m_id);
                break;
            }
            break;
        }
        m_queue.remove(0, 0);
    }
}
