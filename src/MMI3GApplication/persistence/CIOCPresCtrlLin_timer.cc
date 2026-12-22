/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayD1Ev=0x080728e0 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceTimer __asm__("d_09d03d84");
extern const char textNoAnswer[] __asm__("s_096c9ea4");
extern const char textTimeout[] __asm__("s_096c9ed8");
extern const char textUnknownType[] __asm__("s_096c9ee4");
extern const char *const logPrefix __asm__("d_09a50338");
extern const char *const logName __asm__("d_09a50334");

void CIOCPresCtrlLinDevices::processTimer(const CHBTimerEvent *event)
{
    CHBTrace trace(&traceTimer);
    if (hbTimerEquals(event->timer(), m_responseTimer)) {
        trace.warning(textNoAnswer, logPrefix, logName);
        switch (m_operation) {
        case READ_INT:
            m_stub->responseReadInt(3, m_key, 0x7fffffff, 8);
            break;
        case WRITE_VALUE:
            m_stub->responseWriteInt(3, m_key, 8);
            break;
        case READ_STRING:
            m_stub->responseReadString(3, m_key, textTimeout, 8);
            break;
        case WRITE_STRING:
            m_stub->responseWriteString(3, m_key, 8);
            break;
        case READ_BUFFER: {
            CPersistenceData data;
            m_stub->responseReadBuffer(3, m_key, data, 8);
            break;
        }
        case WRITE_BUFFER:
            m_stub->responseWriteBuffer(3, m_key, 8);
            break;
        case READ_ARRAY: {
            CPersistenceIntArray data;
            m_stub->responseReadArray(3, m_key, data, 8);
            break;
        }
        case WRITE_ARRAY:
            m_stub->responseWriteArray(3, m_key, 8);
            break;
        default:
            trace.error(textUnknownType);
            break;
        }
        stopTimer(RESPONSE_TIMER);
        CIOCPresCtrlLinDevices::resetRequest();
        CIOCPresCtrlLinDevices::processNextQueueElem();
    } else if (hbTimerEquals(event->timer(), m_queueTimer)) {
        stopTimer(QUEUE_TIMER);
        CIOCPresCtrlLinDevices::processNextQueueElem();
    }
}
