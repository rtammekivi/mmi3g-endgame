/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CSWNumberListC1Ev=0x08099b5c */
/* asmtree-syms: */
#include "CASWDLManagerStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_traceGeneral __asm__("d_09ce5450");
extern const CHBTraceInfo s_traceHasNo __asm__("d_09ce5420");
extern const CHBTraceInfo s_traceNotActive __asm__("d_09ce542c");
extern const char s_initial[] __asm__("s_095c8c84");
extern const char s_noGeneral[] __asm__("s_095c8c9c");
extern const char s_different[] __asm__("s_095c8cc0");
extern const char s_general[] __asm__("s_095c8cec");
extern const char s_false[] __asm__("s_095c8d00");
extern const char s_true[] __asm__("s_095c8d1c");
extern const char s_notActive[] __asm__("s_095c8dd4");

static inline int isNotStarted(int state)
{
    return state != 0 && state != 1 && state != 7;
}

static inline int isNotFinished(int state)
{
    return state != 8 && state != 2;
}

int CASWDLManagerStates::getGeneralState()
{
    CHBTrace trace(&s_traceGeneral);
    if (m_states.count() == 0) {
        trace.info(s_initial);
        return Initial;
    }
    int state = m_states.value(0);
    if (isNotStarted(state) && isNotFinished(state)) {
        trace.info(s_noGeneral, state);
        return NoGeneralState;
    }
    for (int i = 1; i < m_states.count(); ++i) {
        int other = m_states.value(i);
        if (other != state) {
            trace.info(s_different, state, other);
            return NoGeneralState;
        }
    }
    trace.info(s_general, state);
    return state;
}

bool CASWDLManagerStates::hasNoDeviceState(int state)
{
    CHBTrace trace(&s_traceHasNo);
    for (int i = 0; i < m_states.count(); ++i) {
        if (state == m_states.value(i)) {
            trace.info(s_false, state);
            return false;
        }
    }
    trace.info(s_true, state);
    return true;
}

CSWNumberList CASWDLManagerStates::devicesInState(int state)
{
    CSWNumberList devices;
    for (int i = 0; i < m_states.count(); ++i) {
        if (state == m_states.value(i))
            devices.append(m_states.key(i));
    }
    return devices;
}

void CASWDLManagerStates::setStateForNotActiveDevices(int state)
{
    CHBTrace trace(&s_traceNotActive);
    for (int i = 0; i < m_states.count(); ++i) {
        if (!isActive(m_states.value(i))) {
            m_states.set(m_states.key(i), state);
            if (trace.isEnabled(64)) {
                const int &device = m_states.key(i);
                trace.debug(s_notActive, state, device);
            }
        }
    }
}

int CASWDLManagerStates::getState(int device)
{
    int index = m_states.find(device);
    if (index == -1) {
        int state = getGeneralState();
        if (m_states.count() == 0 || state == NoGeneralState)
            state = Unknown;
        setState(state, device);
        return state;
    }
    return m_states.value(index);
}
