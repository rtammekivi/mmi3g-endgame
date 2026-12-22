/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiHmiProcessDiagnosis __asm__("d_09d0427c");
extern const char sUnexpectedEvent[] __asm__("s_096cf758");
extern const char sInvalidRequestType[] __asm__("s_096cf79c");

void CEngineeringAccessHmi::processDiagnosis(const SEngineeringEvent &event)
{
    CHBTrace trace(&tiHmiProcessDiagnosis);
    long long token = eventToken(event.m_proxy, event.m_code);
    switch (event.m_type) {
    case 0x200:
        trace.warning(sUnexpectedEvent, event.m_code);
        break;
    case 0x201:
        respondTimeout(token);
        break;
    case 0x202: {
        while (true) {
            signed char index = m_requests.find(token);
            if (index == -1)
                break;
            m_request = m_requests.at(index);
            m_requests.remove(index, index);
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
                trace.error(sInvalidRequestType, m_request.m_type);
                break;
            }
        }
        break;
    }
    case 0x203:
        respondDisconnected(token);
        break;
    case 0x205:
        respondOffline(token);
        break;
    default:
        respondError(token);
        break;
    }
}
