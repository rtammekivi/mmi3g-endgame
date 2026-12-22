/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CRequestC1Ei=0x088c7dac */
#include "CDiagHMIMethodImpl.h"

extern const CHBTraceInfo traceStoredEngineeringMenuState __asm__("d_09d0124c");
extern const CHBTraceInfo traceStoredMenuTimeOut __asm__("d_09d012a0");
extern const CHBTraceInfo traceStoredTrafficProgramState __asm__("d_09d012d0");
extern const CHBTraceInfo traceStoredPopupOnLanguageSwitch __asm__("d_09d012f4");

void CDiagHMIMethodImpl::requestStoredTrafficProgramState()
{
    CHBTrace trace(&traceStoredTrafficProgramState);
    int index = m_queues.find(11);
    if (index == -1)
        hbAssertFailed(380, fileName);
    m_queues.at(index)->m_queue.append(new CRequest(currentStream()));
    m_agent->readInt(4, 0x1002);
    m_readIntRequests++;
}

void CDiagHMIMethodImpl::requestStoredMenuTimeOut()
{
    CHBTrace trace(&traceStoredMenuTimeOut);
    int index = m_queues.find(17);
    if (index == -1)
        hbAssertFailed(328, fileName);
    m_queues.at(index)->m_queue.append(new CRequest(currentStream()));
    m_agent->readInt(4, 0x1001);
    m_readIntRequests++;
}

void CDiagHMIMethodImpl::requestStoredEngineeringMenuState()
{
    CHBTrace trace(&traceStoredEngineeringMenuState);
    int index = m_queues.find(18);
    if (index == -1)
        hbAssertFailed(286, fileName);
    m_queues.at(index)->m_queue.append(new CRequest(currentStream()));
    m_agent->readInt(4, 0x1004);
    m_readIntRequests++;
}

void CDiagHMIMethodImpl::requestStoredPopupOnLanguageSwitch()
{
    CHBTrace trace(&traceStoredPopupOnLanguageSwitch);
    int index = m_queues.find(13);
    if (index == -1)
        hbAssertFailed(224, fileName);
    m_queues.at(index)->m_queue.append(new CRequest(currentStream()));
    m_agent->readInt(0, 0x2063e);
    m_readIntRequests++;
}
