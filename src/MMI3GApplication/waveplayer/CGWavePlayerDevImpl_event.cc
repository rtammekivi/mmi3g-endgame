/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CWavePlayEventC1ERKS_=0x08546c3c _ZN12CMOSTPayloadC1Ev=0x0807dd08 _ZN12CMOSTPayloadD1Ev=0x0807d524 */
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const unsigned char playErrorCode __asm__("s_095557d0");
extern const char sGoingToState[] __asm__("s_09556520");
extern const char sNoJobPending[] __asm__("s_09556c38");
extern const char sDeviceError[] __asm__("s_09556c94");

enum { HW_STARTED = 1, HW_RESTARTED = 2, HW_ABORTED = 3, HW_FINISHED = 4, HW_DEVICE_ERROR = 5 };

static inline int isStopping(int state)
{
    return state == STATE_REQUEST_STOP || state == STATE_STOPPED;
}

CGWavePlayerState *CGWavePlayerDevImpl::getState(int state)
{
    CHBTrace trace(&traceWavePlayer);
    int key = state;
    int index = m_states.find(key);
    if (index != -1) {
        CGWavePlayerState *found = m_states.at(index);
        if (found) {
            if (isStopping(state)) {
                trace.info(sGoingToState, m_instanceId, stateName(state));
                m_player->stop();
            }
            return found;
        }
        return &m_errorState;
    }
    return &m_errorState;
}

void CGWavePlayerDevImpl::sendMOSTPlayError(int error)
{
    CMOSTPayload payload;
    if (error == 4) {
        payload.m_bytes.append(playErrorCode);
    } else {
        unsigned char code = error;
        payload.m_bytes.append(code);
    }
    m_wavePlay->setOpType(32);
    m_wavePlay->setPayload(payload);
    m_wavePlay->send();
}

void CGWavePlayerDevImpl::processHWEvent(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    CWavePlayEvent event(*(const CWavePlayEvent *)&msg->header);
    if (event.instanceId() == m_instanceId) {
        switch (event.kind()) {
        case HW_FINISHED:
            ((CGWavePlayerPlayStates *)m_stateMachine.current())->processHWStopped(msg);
            break;
        case HW_STARTED:
            ((CGWavePlayerPlayStates *)m_stateMachine.current())->processHWStarted(msg);
            break;
        case HW_ABORTED:
            if (!triggerSendPlayToHW())
                trace.error(sNoJobPending, m_instanceId);
            break;
        case HW_DEVICE_ERROR:
            trace.warning(sDeviceError, m_instanceId, event.instanceId());
            ((CGWavePlayerPlayStates *)m_stateMachine.current())->processHWStopped(msg);
            break;
        case HW_RESTARTED:
            break;
        }
    }
}
