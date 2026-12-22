/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN18CDiagHMIMethodImplC1EP22CSPHDiagHMIAttribsImpl=0x088ca2fc _ZTV18CDiagHMIMethodImpl=0x0969f694 _ZN22CSPHDiagHMIMethodsStubC2Ev=0x09176a7c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN13CMethodQueuesC1Ev=0x088c8f30 _ZN18CPendingAttributesC1Ev=0x088c7de0 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN13CRequestQueueC1Ev=0x088c7e30 _ZN13CRequestQueueD1Ev=0x088c7e46 */
#include "CHBTrace.h"
#include "CDiagHMIMethodImpl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d0136c");
extern const TDiagPersistenceAgent::Callback persistenceCallback __asm__("d_0969fbc4");

static inline int rejected(CMethodQueues &queues, const int &method, const CRequestQueue &queue)
{
    return queues.add(method, queue) ^ 1;
}

CDiagHMIMethodImpl::CDiagHMIMethodImpl(CSPHDiagHMIAttribsImpl *attribs)
    : m_attribs(attribs), m_languageResponses(0), m_timer(0), m_writeIntRequests(0), m_readIntRequests(0),
      m_writeDataRequests(0), m_readDataRequests(0)
{
    CHBTrace trace(&traceConstructor);
    m_agent = TDiagPersistenceAgent::create(this, persistenceCallback);
    if (!m_agent)
        hbAssertFailed(115, fileName);
    m_timer = new CHBTimer(this);
    if (!m_timer)
        hbAssertFailed(118, fileName);
    if (rejected(m_queues, 13, CRequestQueue()))
        hbAssertFailed(121, fileName);
    if (rejected(m_queues, 18, CRequestQueue()))
        hbAssertFailed(122, fileName);
    if (rejected(m_queues, 17, CRequestQueue()))
        hbAssertFailed(123, fileName);
    if (rejected(m_queues, 11, CRequestQueue()))
        hbAssertFailed(124, fileName);
    preInitializeAttributes();
}
