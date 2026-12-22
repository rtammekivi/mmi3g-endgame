/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOCPresCtrlDevices.h"

int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");
void logMessage(const char *module, int id, const char *text, int a, int b) __asm__("FUN_09027c40");

extern const CHBTraceInfo traceTimerEvent __asm__("d_09d039dc");
extern const char *logModule __asm__("d_09a50330");
extern const char textTooLongBusy[] __asm__("s_096c8434");
extern const char logRetry[] __asm__("s_096c8478");
extern const char textRetry[] __asm__("s_096c84a0");
extern const char textStopTimer[] __asm__("s_096c84e4");
extern const char logTypeNotAllowed[] __asm__("s_096c8530");
extern const char textNoAnswer[] __asm__("s_096c8554");
extern const char logNoAnswer[] __asm__("s_096c85c4");
extern const char textNotConnected[] __asm__("s_096c85f4");
extern const char logNotConnected[] __asm__("s_096c8644");
extern const char textWriteInt[] __asm__("s_096c8674");
extern const char textWriteString[] __asm__("s_096c869c");
extern const char textWriteBuffer[] __asm__("s_096c86c8");
extern const char textReadInt[] __asm__("s_096c86f4");
extern const char textReadString[] __asm__("s_096c871c");
extern const char textIocNotConnected[] __asm__("s_096c8748");
extern const char textReadBuffer[] __asm__("s_096c875c");
extern const char textUnknownId[] __asm__("s_096c8788");
extern const char textUnknownType[] __asm__("s_096c87a8");

void CIOCPresCtrlPersistence::processTimerEvent(const CHBTimerEvent *event)
{
    CHBTrace trace(&traceTimerEvent);
    char text[60];
    if (hbTimerEquals(event->timer(), m_11c[0])) {
        stopTimer(0);
        if ((unsigned)m_12c > 4) {
            trace.error(textTooLongBusy);
            char zero = 0;
            formatText(text, logRetry, m_queue.at(0).m_key);
            logMessage(logModule, 69, text, 0, zero);
            m_12c = zero;
            sendResponseError(9);
            m_queue.remove(0, 0);
        } else {
            trace.warning(textRetry);
            m_12c++;
        }
        finishResponse();
    } else if (hbTimerEquals(event->timer(), m_11c[1])) {
        trace.warning(textStopTimer);
        formatText(text, logTypeNotAllowed);
        logMessage(logModule, 69, text, 0, 0);
        stopTimer(1);
    } else if (hbTimerEquals(event->timer(), m_11c[2])) {
        trace.error(textNoAnswer, m_key, (unsigned short)m_id);
        formatText(text, logNoAnswer, m_key, m_operation);
        logMessage(logModule, 69, text, 0, 0);
        sendResponseError(8);
        retryRequest();
        return;
    } else if (hbTimerEquals(event->timer(), m_connectTimer)) {
        trace.error(textNotConnected);
        stopTimer(3);
        formatText(text, logNotConnected, m_queue.size());
        logMessage(logModule, 69, text, 0, 0);
        for (int i = 0; i < m_queue.size(); i++) {
            switch (m_queue.at(i).m_type) {
            case WRITE_REQUEST:
                if (m_queue.at(i).m_value != -1) {
                    trace.warning(textWriteInt, m_queue.at(i).m_key);
                    const long long &key = m_queue.at(i).m_key;
                    m_stub->responseWriteInt(3, key, 6);
                } else if (m_queue.at(i).m_text.size() != 0) {
                    trace.warning(textWriteString, m_queue.at(i).m_key);
                    const long long &key = m_queue.at(i).m_key;
                    m_stub->responseWriteString(3, key, 6);
                } else if (m_queue.at(i).m_data.size() != 0) {
                    trace.warning(textWriteBuffer, m_queue.at(i).m_key);
                    const long long &key = m_queue.at(i).m_key;
                    m_stub->responseWriteBuffer(3, key, 6);
                }
                break;
            case READ_REQUEST:
                switch (m_queue.at(i).m_id) {
                case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
                case 30: case 31: case 33: case 35: case 36: case 46: case 47: case 48: case 56: case 57:
                case 59: case 60: case 64: {
                    trace.warning(textReadInt, m_queue.at(i).m_key);
                    const long long &key = m_queue.at(i).m_key;
                    m_stub->responseReadInt(3, key, 0x7fffffff, 6);
                    break;
                }
                case 3: case 6: case 10: case 34: case 37: {
                    trace.warning(textReadString, m_queue.at(i).m_key);
                    const long long &key = m_queue.at(i).m_key;
                    m_stub->responseReadString(3, key, CHBString(textIocNotConnected), 6);
                    break;
                }
                case 7: case 8: case 15: {
                    trace.warning(textReadBuffer, m_queue.at(i).m_key);
                    CPersistenceData data;
                    const long long &key = m_queue.at(i).m_key;
                    m_stub->responseReadBuffer(3, key, data, 6);
                    break;
                }
                case 49:
                    if ((m_queue.at(i).m_key > 0x13ffff && m_queue.at(i).m_key <= 0x14001a) ||
                        m_queue.at(i).m_key == 0x14002c || m_queue.at(i).m_key == 0x14002d ||
                        m_queue.at(i).m_key == 0x14002e || m_queue.at(i).m_key == 0x140028 ||
                        m_queue.at(i).m_key == 0x140032 || m_queue.at(i).m_key == 0x140025) {
                        trace.warning(textReadInt, m_queue.at(i).m_key);
                        const long long &key = m_queue.at(i).m_key;
                        m_stub->responseReadInt(3, key, 0x7fffffff, 6);
                    } else if (m_queue.at(i).m_key == 0x140020 || m_queue.at(i).m_key == 0x140021 ||
                               m_queue.at(i).m_key == 0x140030 || m_queue.at(i).m_key == 0x140022 ||
                               m_queue.at(i).m_key == 0x140023 || m_queue.at(i).m_key == 0x140026 ||
                               m_queue.at(i).m_key == 0x140027 || m_queue.at(i).m_key == 0x140029 ||
                               m_queue.at(i).m_key == 0x140031 || m_queue.at(i).m_key == 0x14002a ||
                               m_queue.at(i).m_key == 0x14002f || m_queue.at(i).m_key == 0x14002b) {
                        trace.warning(textReadBuffer, m_queue.at(i).m_key);
                        CPersistenceData data;
                        const long long &key = m_queue.at(i).m_key;
                        m_stub->responseReadBuffer(3, key, data, 6);
                    }
                    break;
                default:
                    trace.warning(textUnknownId, m_queue.at(i).m_id);
                    break;
                }
                break;
            default:
                trace.warning(textUnknownType, m_queue.at(i).m_type);
                break;
            }
        }
        m_queue.clear();
        return;
    }
    CIOCPresCtrlPersistence::processNextQueueElem();
}
