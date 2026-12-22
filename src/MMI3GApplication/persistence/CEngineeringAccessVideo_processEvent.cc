/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiVideoProcessEvent __asm__("d_09d043f0");
extern const char sEventId[] __asm__("s_096d1fd8");
extern const char sRequestOk[] __asm__("s_096d205c");
extern const char sDetection[] __asm__("s_096d2070");
extern const char sSignalStatus[] __asm__("s_096d20a8");
extern const char sMissingImplementation[] __asm__("s_096d1ff0");
extern const char sUnexpectedEvent[] __asm__("s_096d20d8");
extern const char sRequestInvalid[] __asm__("s_096d20f4");
extern const char sAttributeOk[] __asm__("s_096d210c");
extern const char sInvalidCaller[] __asm__("s_096d2120");
extern const char sAttributeInvalid[] __asm__("s_096d21a0");
extern const char sRequestBusy[] __asm__("s_096d21b4");
extern const char sUnhandledError[] __asm__("s_096d21c4");

void CEngineeringAccessVideo::selectedSource(const CVideoSourceList &sources, int &selected)
{
    int source = 0;
    int count = sources.size();
    for (int i = 0; i < count; i++) {
        if (sources.at(i).m_active == 1) {
            source = sources.at(i).m_source;
            break;
        }
    }
    switch (source) {
    case 3:
        selected = 1;
        break;
    case 2:
        selected = 2;
        break;
    case 11:
        selected = 3;
        break;
    case 4:
        selected = 4;
        break;
    default:
        selected = 0;
        break;
    }
}

void CEngineeringAccessVideo::processEvent(const SEngineeringEvent &event)
{
    CHBTrace trace(&tiVideoProcessEvent);
    long long token = eventToken(event.m_proxy, event.m_code);
    signed char index;
    trace.info(sEventId, event.m_code);
    switch (event.m_type) {
    case 0x200:
        trace.info(sRequestOk);
        switch (event.m_code) {
        case 0x80000003: {
            trace.info(sDetection);
            CVideoInputTest *test = m_inputTest;
            int error = test->error();
            int color = test->color();
            int frequency = test->frequency();
            int status = test->signalStatus();
            m_result = 0;
            trace.info(sSignalStatus, status, error, color, frequency);
            for (;;) {
                index = m_requests.find(token);
                if (index == -1)
                    break;
                m_request = m_requests.at(index);
                m_requests.remove(index);
                if (status == 2)
                    m_intResult = 1;
                else
                    m_intResult = 0;
                if (m_request.m_key < 0x170000 || m_request.m_key > 0x170003) {
                    trace.error(sMissingImplementation, m_request.m_key);
                    respondFailure(m_request, 4);
                    break;
                }
                respondReadInt(m_request.m_key);
            }
            break;
        }
        default:
            trace.info(sUnexpectedEvent, event.m_code);
            break;
        }
        break;
    case 0x201:
        trace.info(sRequestInvalid);
        respondTimeout(token);
        break;
    case 0x202:
        trace.info(sAttributeOk);
        for (;;) {
            index = m_requests.find(token);
            if (index == -1)
                break;
            m_request = m_requests.at(index);
            m_requests.remove(index);
            switch (m_request.m_type) {
            case 0:
                requestReadInt(m_request.m_key);
                break;
            case 2:
                requestReadBuffer(m_request.m_key);
                break;
            case 4:
                requestReadString(m_request.m_key);
                break;
            default:
                trace.error(sInvalidCaller, m_request.m_type);
                break;
            }
        }
        break;
    case 0x203:
        trace.info(sAttributeInvalid);
        respondDisconnected(token);
        break;
    case 0x205:
        trace.info(sRequestBusy);
        respondOffline(token);
        break;
    default:
        trace.info(sUnhandledError);
        respondError(token);
        break;
    }
}
