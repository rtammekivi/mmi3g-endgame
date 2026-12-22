/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN15CGNavDevOnOffSMC1EP12CGNavDevCtrl=0x08d96250 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV15CGNavDevOnOffSM=0x0984a128 */
#include "CGNavDevCtrl.h"
#include "CGNavDevOnOffSM.h"

extern const char s_cGNavDevOnOffSM[] __asm__("s_0984a2dc");
extern const char s_navStateOfOperationReceived[] __asm__("s_0984a194");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984a1bc");
extern const char s_recveivedAnUnknownNavstate[] __asm__("s_0984a264");
extern const char s_sInoperable[] __asm__("s_0984a288");
extern const char s_sDisconnected[] __asm__("s_0984a294");
extern const char s_sOperable[] __asm__("s_0984a2a4");
extern const char s_unkownState[] __asm__("s_0984a2b0");
extern const char s_stateMIsConnected[] __asm__("s_0984a2c0");
extern const CHBTraceInfo traceNavigationTopicOnOff __asm__("d_09d0f80c");

CGNavDevOnOffSM::CGNavDevOnOffSM(CGNavDevCtrl *controller)
    : CGNavDevMachine(s_cGNavDevOnOffSM, controller), m_timer(self()), m_navState(NAV_STATE_UNKNOWN)
{
}

void CGNavDevOnOffSM::reset()
{
    CGNavDevMachine::reset();
    observe(0x23c, 0);
    m_isConnected = 1;
    setState(STATE_INOPERABLE);
    m_navState = NAV_STATE_UNKNOWN;
    m_timer.start(60000, 1);
    controller()->setETC_NavState(m_navState);
}

void CGNavDevOnOffSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicOnOff);
    if (message.functionId() == 0x23c) {
        const int navState = controller()->device().functions()->operability()->status().get();
        if (trace.isEnabled(64))
            trace.debug(s_navStateOfOperationReceived, navStateOfOperationName(navState), navState);
        setNavState(navState);
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevOnOffSM::setNavState(int navState)
{
    CHBTrace trace(&traceNavigationTopicOnOff);
    int state = m_navState;
    switch (navState) {
    case 0:
        state = NAV_STATE_OFF;
        break;
    case 4:
    case 128:
        if (this->state() != STATE_OPERABLE)
            state = NAV_STATE_STARTING;
        break;
    case 2:
        m_timer.stop();
        state = NAV_STATE_OPERABLE;
        break;
    case 129:
    case 130:
    case 131:
        break;
    default:
        trace.warning(s_recveivedAnUnknownNavstate);
        state = NAV_STATE_UNKNOWN;
        break;
    }
    if (state != m_navState) {
        setState(state == NAV_STATE_OPERABLE ? STATE_OPERABLE : STATE_INOPERABLE);
        m_navState = state;
        controller()->setETC_NavState(state);
    }
}

const char *CGNavDevOnOffSM::stateName() const
{
    const char *name;
    switch (state()) {
    case STATE_INOPERABLE:
        name = s_sInoperable;
        break;
    case STATE_DISCONNECTED:
        name = s_sDisconnected;
        break;
    case STATE_OPERABLE:
        name = s_sOperable;
        break;
    default:
        name = s_unkownState;
        break;
    }
    return name;
}

CHBString CGNavDevOnOffSM::stateText() const
{
    CHBString text;
    text.format(s_stateMIsConnected, stateName(), m_isConnected);
    return name() += text;
}
