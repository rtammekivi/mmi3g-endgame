/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPIPodCtrl.h"

enum { EVENT_MEDIUM = 0x80000001 };
enum { MEDIUM_REMOVED = 1 };
enum { STATUS_INVALID = 1 };

extern const CHBTraceInfo traceMediastoreEvent __asm__("d_09cf89c8");
extern const char msgRemoved[] __asm__("s_095f45b0");
extern const char msgNotPresent[] __asm__("s_095f45f4");

void CPIPodCtrl::processMediastoreEvent(const SIPodMediastoreEvent &event)
{
    if (event.m_id == EVENT_MEDIUM) {
        const unsigned &mediumEvent = m_hub->event();
        const long long &medium = m_hub->eventMedium();
        if (mediumEvent <= MEDIUM_REMOVED) {
            CHBTrace trace(&traceMediastoreEvent);
            if (trace.isEnabled(64))
                trace.debug(msgRemoved, medium, m_data.mediumID(), m_data.getDeviceID());
            m_isMediumRemoved = 1;
            if (mediumEvent == MEDIUM_REMOVED && m_data.mediumID() == medium && m_data.isEnabled()) {
                trace.info(msgNotPresent);
                if (m_data.isActive()) {
                    m_data.setStatus(STATUS_INVALID);
                    reset();
                    m_responses->responseError(0xc0000002);
                    m_responses->responseError(0xc0000006);
                    m_responses->responseError(0xc0000005);
                    m_responses->responseError(0x80000000);
                }
            }
        }
    }
}
