/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIP15CGNavDevCommandEixEi=0x0805f3e4 _ZN7CHBListIP15CGNavDevCommandE6removeEii=0x080772e0 _ZN7CHBListIP15CGNavDevCommandE6appendERKS1_=0x0805f580 */
#include "CGNavDevCommandQueueSM.h"

template <> CGNavDevCommand *&CHBList<CGNavDevCommand *>::operator[](int i);
template <> void CHBList<CGNavDevCommand *>::append(CGNavDevCommand *const &value);
template <> void CHBList<CGNavDevCommand *>::remove(int first, int last);

extern const CHBTraceInfo traceCommandQueue __asm__("d_09d0f854");
extern const char textAbortAll[] __asm__("s_0984c324");
extern const char textNext[] __asm__("s_0984c350");
extern const char textLateError[] __asm__("s_0984c380");
extern const char textUnprocessedError[] __asm__("s_0984c3cc");
extern const char textLateEvent[] __asm__("s_0984c40c");
extern const char textUnprocessedEvent[] __asm__("s_0984c458");
extern const char textAdd[] __asm__("s_0984c498");

const char *functionName(int functionId) __asm__("FUN_08d883f8");

enum { TRACE_DEBUG = 64 };

void CGNavDevCommandQueueSM::abortAll()
{
    CHBTrace trace(&traceCommandQueue);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textAbortAll, m_name.c_str());
    while (m_commands.count() > 0) {
        m_commands[0]->abort();
        m_commands.remove(0, 0);
    }
}

void CGNavDevCommandQueueSM::runNext()
{
    CHBTrace trace(&traceCommandQueue);
    if (m_commands.count() > 0) {
        setState(STATE_PROCESSING);
        m_current = m_commands[0];
        m_commands.remove(0, 0);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(textNext, m_name.c_str(), m_current->toString().c_str(), m_commands.count());
        m_current->run(this);
        m_timer.start(30000, 1);
    }
}

void CGNavDevCommandQueueSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceCommandQueue);
    if (m_current) {
        if (m_current->processError(message)) {
            if (m_isTimeExceeded == 1) {
                m_isTimeExceeded = 0;
                trace.warning(textLateError, m_name.c_str(), m_current->toString().c_str());
            }
            m_current = 0;
            setState(STATE_IDLE);
            m_timer.stop();
            runNext();
        }
        return;
    }
    trace.warning(textUnprocessedError, functionName(message.functionId()), message.functionId(), stateName().c_str());
}

void CGNavDevCommandQueueSM::processEvent(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceCommandQueue);
    if (m_current) {
        if (m_current->processResult(message)) {
            if (m_isTimeExceeded == 1) {
                m_isTimeExceeded = 0;
                trace.warning(textLateEvent, m_name.c_str(), m_current->toString().c_str());
            }
            m_current = 0;
            setState(STATE_IDLE);
            m_timer.stop();
            runNext();
        }
        return;
    }
    trace.warning(textUnprocessedEvent, functionName(message.functionId()), message.functionId(), stateName().c_str());
}

void CGNavDevCommandQueueSM::add(CGNavDevCommand *command)
{
    CHBTrace trace(&traceCommandQueue);
    if (command) {
        m_commands.append(static_cast<CGNavDevCommand *>(command));
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(textAdd, command->toString().c_str(), m_name.c_str(), m_commands.count());
    }
    if (state() != STATE_PROCESSING)
        runNext();
}
