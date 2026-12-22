/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN22CSPHDiagHMIMethodsStubD2Ev=0x09176aa8 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN13CMethodQueuesD1Ev=0x088c8d58 _ZN8CHBTimerD1Ev=0x08094ab4 _ZTV18CDiagHMIMethodImpl=0x0969f694 _ZN18CDiagHMIMethodImplD1Ev=0x088c8e40 _ZN18CDiagHMIMethodImplD0Ev=0x088c8d7c */
#include "CDiagHMIMethodImpl.h"

extern const CHBTraceInfo traceDestructor __asm__("d_09d01360");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d01330");
extern const char textNotCompleted[] __asm__("s_0969f958");
extern const char textRequests[] __asm__("s_0969f998");
extern const bool failed __asm__("d_0969f744");

CDiagHMIMethodImpl::~CDiagHMIMethodImpl()
{
    CHBTrace trace(&traceDestructor);
    delete m_agent;
    if (m_timer) {
        m_timer->stop();
        delete m_timer;
    }
}

void CDiagHMIMethodImpl::processEvent()
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(textNotCompleted);
    responseSetAllLanguages(failed);
    m_writeDataRequests -= 3;
    trace.info(textRequests, m_writeDataRequests);
    if (m_writeDataRequests == 0)
        m_agent->cancelWriteData();
}
