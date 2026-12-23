/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZTV13CGAppMonSlave=0x09858990 _ZN13CGAppMonSlaveC1Ev=0x08de5fa8 _ZN13CGAppMonSlaveC1Et=0x08de5f58 _ZN7CHBListI13CGAppMonSlaveE7reserveEi=0x08de268c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CGApplicationMonitor.h"

extern const CHBTraceInfo traceAnswer __asm__("d_09d0fff8");
extern const CHBTraceInfo traceTimer __asm__("d_09d10004");
extern const char s_errorStored[] __asm__("s_098589a4");
extern const char s_unexpectedEvent[] __asm__("s_098589e8");
extern const char s_cancelError[] __asm__("s_09858a24");

void CGAppMonSlave::reset()
{
    m_requests = 0;
    m_isAnswered = 0;
    m_errorState = ERROR_NONE;
    m_diagAddress = 0;
    if (m_timer.isActive() == 1)
        m_timer.stop();
}

void CGAppMonSlave::processEvent(CHBTimerEvent &event)
{
    CHBTrace trace(&traceTimer);
    if (m_timer.matches(event.m_timerId)) {
        if (m_errorState == ERROR_PENDING && m_diagnostics) {
            m_errorState = ERROR_STORED;
            m_diagnostics->storeError(m_diagAddress);
            trace.warning(s_errorStored, m_diagAddress);
        } else {
            trace.warning(s_unexpectedEvent);
        }
    }
}

void CGAppMonSlave::setAnswered()
{
    CHBTrace trace(&traceAnswer);
    switch (m_errorState) {
    case ERROR_NONE:
        m_isAnswered = 1;
        break;
    case ERROR_PENDING:
        trace.warning(s_cancelError, m_diagAddress);
        reset();
        break;
    }
}

CGAppMonSlave::CGAppMonSlave(unsigned short nodeAddress)
    : m_timer(this), m_diagnostics(0), m_nodeAddress(nodeAddress), m_requests(0), m_isAnswered(0),
      m_errorState(ERROR_NONE), m_diagAddress(0)
{
}

CGAppMonSlave::CGAppMonSlave()
    : m_timer(this), m_diagnostics(0), m_nodeAddress(0xffff), m_requests(0), m_isAnswered(0),
      m_errorState(ERROR_NONE), m_diagAddress(0)
{
}

template <> void hbListCopy(CGAppMonSlave *to, const CGAppMonSlave *from, int count) __asm__("FUN_08de23c4");
template void CHBList<CGAppMonSlave>::reserve(int count);
