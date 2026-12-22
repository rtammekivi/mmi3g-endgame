/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CNavRequestC1Eiij18SNavRequestHandlerRK12CMostPayload=0x0815d384 _ZN11CNavRequestD1Ev=0x0815d3ac _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CNavRequest.h"

class CHBEvent {
public:
    int m_0[5];
    int m_timerId;
};

int isTimer(int timerId, const CNavRequestTimer &timer) __asm__("FUN_080949b0");

typedef int (*Handler)(char *object, const CMostPayload &payload);

CNavRequest::CNavRequest(int type, int id, unsigned mask, SNavRequestHandler handler, const CMostPayload &payload)
    : m_type(type), m_id(id), m_mask(mask), m_handler(handler), m_payload(payload)
{
}

void CNavRequestQueue::startTimer(int milliseconds)
{
    if (m_timer.isRunning() == 1)
        m_timer.stop();
    m_timer.start(milliseconds, 1);
}

void CNavRequestQueue::process()
{
    if (!m_isLocked && m_requests.count() > 0) {
        int result = 0;
        while (m_requests.count() > 0) {
            if (m_requests[0].m_handler.m_function) {
                const SNavRequestHandler &handler = m_requests[0].m_handler;
                char *target = m_target;
                SNavRequestHandler function = handler;
                target += function.m_offset;
                const CMostPayload &payload = m_requests[0].m_payload;
                result = ((function.m_function & 1) ? *(Handler *)(*(int *)(m_target + function.m_offset) + function.m_function - 1) : (Handler)function.m_function)(target, payload);
                startTimer(m_timeout);
            }
            if (!(m_requests[0].m_id == 7 && m_requests[0].m_type == 3) && result)
                break;
            result = 0;
            m_requests.remove(0, 0);
        }
    }
    m_isLocked = 0;
}

void CNavRequestQueue::onReply(int type, int id, int mask)
{
    if (m_requests.count() > 0 && m_requests[0].m_type == type && m_requests[0].m_id == id && m_requests[0].m_mask == mask) {
        m_requests.remove(0, 0);
        while (m_requests.count() > 0) {
            int result = 0;
            if (m_requests[0].m_handler.m_function) {
                const SNavRequestHandler &handler = m_requests[0].m_handler;
                char *target = m_target;
                SNavRequestHandler function = handler;
                target += function.m_offset;
                const CMostPayload &payload = m_requests[0].m_payload;
                result = ((function.m_function & 1) ? *(Handler *)(*(int *)(m_target + function.m_offset) + function.m_function - 1) : (Handler)function.m_function)(target, payload);
                startTimer(m_timeout);
            }
            if (!(m_requests[0].m_id == 7 && m_requests[0].m_type == 3) && result)
                break;
            m_requests.remove(0, 0);
        }
    }
}

void CNavRequestQueue::onTimer(const CHBEvent &event)
{
    if (isTimer(event.m_timerId, m_timer)) {
        if (m_requests.count() > 0)
            m_requests.remove(0, 0);
        process();
    }
}
