/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CGNavDevMachine8setStateEs=0x08d6883e _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN19CGNavDevCommandListC1Ev=0x08d9ff68 _ZN22CGNavDevCommandQueueSMC1EP12CGNavDevCtrlRK9CHBString=0x08d9ff88 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV22CGNavDevCommandQueueSM=0x0984c1b8 */
#include "CGNavDevCtrl.h"
#include "CGNavDevCommandQueueSM.h"

extern const char s_cGNavDevCommandQueueSM[] __asm__("s_0984c30c");
extern const char s_cQNoMOSTResponseAfterSecondsForQCommand[] __asm__("s_0984c244");
extern const char s_cQReceivedAnInvalidTimerQ[] __asm__("s_0984c284");
extern const char s_stateSizeOfCommandQueue[] __asm__("s_0984c2d8");
extern const char s_sIdle[] __asm__("s_0984c2b0");
extern const char s_sDisconnected[] __asm__("s_0984c2b8");
extern const char s_sProcessing[] __asm__("s_0984c2c8");
extern const char s_format[] __asm__("s_0984c2d4");
extern const CHBTraceInfo traceNavigationTopicCommandQueue __asm__("d_09d0f854");

CGNavDevCommandQueueSM::CGNavDevCommandQueueSM(CGNavDevCtrl *controller, const CHBString &queueName)
    : CGNavDevMachine(s_cGNavDevCommandQueueSM, controller), m_command(0), m_timer(self()), m_queueName(queueName), m_isTimedOut(0)
{
    CGNavDevMachine::setState(STATE_DISCONNECTED);
}

void CGNavDevCommandQueueSM::processTimer(const CNavTimerEvent &event)
{
    CHBTrace trace(&traceNavigationTopicCommandQueue);
    if (*event.m_timer == m_timer) {
        if (m_command) {
            trace.warning(s_cQNoMOSTResponseAfterSecondsForQCommand, TIMEOUT_SECONDS, m_queueName.c_str(), m_command->toString().c_str());
            m_isTimedOut = 1;
        }
        m_timer.stop();
        return;
    }
    trace.warning(s_cQReceivedAnInvalidTimerQ, m_queueName.c_str());
}

CHBString CGNavDevCommandQueueSM::stateText() const
{
    CHBString text;
    text.format(s_stateSizeOfCommandQueue, name().c_str(), stateName(), state(), m_commands.count(), m_queueName.c_str());
    return text;
}

const char *CGNavDevCommandQueueSM::stateName() const
{
    const char *name;
    switch (state()) {
    case STATE_IDLE:
        name = s_sIdle;
        break;
    case STATE_DISCONNECTED:
        name = s_sDisconnected;
        break;
    case STATE_PROCESSING:
        name = s_sProcessing;
        break;
    default:
        name = s_format;
        break;
    }
    return name;
}
