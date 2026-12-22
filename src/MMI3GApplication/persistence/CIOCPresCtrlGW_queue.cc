/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceNextElem __asm__("d_09d03808");
extern const char textNothing[] __asm__("s_096c0754");
extern const char textClamp58s[] __asm__("s_096c0780");
extern const char textClamp58d[] __asm__("s_096c0794");
extern const char textUnknown[] __asm__("s_096c07a8");

void CIOCPresCtrlGW::processNextQueueElem()
{
    CHBTrace trace(&traceNextElem);
    if (m_queue.size() == 0) {
        trace.info(textNothing);
        m_busy = 0;
    } else {
        SIOCRequest &request = m_queue.at(0);
        switch (request.m_id) {
        case 25:
            processWriteString(request.key(), 1);
            break;
        case 1002:
            trace.info(textClamp58s);
            processReadInt(0x400002, 1);
            break;
        case 1003:
            trace.info(textClamp58d);
            processReadInt(0x400003, 1);
            break;
        case 8:
        case 9:
        case 21:
        case 32:
        case 1008:
            processReadBuffer(request.key(), 1);
            break;
        default:
            trace.warning(textUnknown, request.m_id);
            break;
        }
        m_queue.remove(0, 0);
    }
}
