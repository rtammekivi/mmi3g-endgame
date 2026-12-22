/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGWavePlayerDevImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const char sFile[] __asm__("s_095557e8");
extern const char sUnknownRequest[] __asm__("s_09555bfc");
extern const char sUnexpectedReason[] __asm__("s_09555c3c");
extern const char sActionFailed[] __asm__("s_095563c8");
extern const char sActivityFailed[] __asm__("s_0955641c");
extern const char sLocked[] __asm__("s_09556478");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CGWavePlayerDevImpl::processWaveReAction(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    if (msg->opType() == OP_SET || msg->opType() == OP_SETGET) {
        switch (m_wavePlay->action()) {
        case 2:
            setNextState(15);
            break;
        case 0:
        case 1:
        case 3:
            setNextState(12);
            break;
        default:
            trace.error(sUnknownRequest, m_instanceId);
            break;
        }
    } else {
        hbAssertFailed(1206, sFile);
        if (msg->opType() == OP_STARTRESULT) {
            switch (m_srcActivity->activity()) {
            case 2:
                setNextState(15);
                break;
            case 0:
            case 1:
                setNextState(12);
                break;
            default:
                trace.error(sUnknownRequest, m_instanceId);
                break;
            }
        } else {
            trace.error(sUnexpectedReason, m_instanceId);
        }
    }
}

bool CGWavePlayerDevImpl::deallocate()
{
    bool failed = false;
    if (m_player) {
        if (m_stateMachine.current()->id() == 15 || m_stateMachine.current()->id() == 16)
            stopPlay();
        if (m_allocated == 1)
            failed = m_player->deallocate();
    }
    if (m_allocated == 1)
        m_allocated = 0;
    else
        failed = true;
    return failed;
}

void CGWavePlayerDevImpl::sendMOSTPlayState(int state)
{
    CHBTrace trace(&traceWavePlayer);
    m_nextState = 21;
    m_srcActivity->setAvailable(1);
    int actionSet;
    int activitySet;
    switch (state) {
    case 12:
        actionSet = m_wavePlay->setAction(0);
        activitySet = m_srcActivity->setActivity(0);
        break;
    case 15:
        actionSet = m_wavePlay->setAction(2);
        activitySet = m_srcActivity->setActivity(2);
        break;
    case 13:
        actionSet = m_wavePlay->setAction(1);
        activitySet = m_srcActivity->setActivity(1);
        break;
    case 14:
        actionSet = m_wavePlay->setAction(3);
        activitySet = m_srcActivity->setActivity(0);
        break;
    default:
        actionSet = m_wavePlay->setAction(0);
        activitySet = m_srcActivity->setActivity(0);
        break;
    }
    if (!actionSet)
        trace.error(sActionFailed, m_instanceId);
    if (!activitySet)
        trace.error(sActivityFailed, m_instanceId);
    m_wavePlay->notify(12);
    while (m_receivers.count() > 0) {
        int receiver = m_receivers.at(0);
        m_wavePlay->sendStatus(receiver, 1);
        m_receivers.remove(m_receivers.at(0));
    }
    if (state == m_requestedState && m_pendingReceiver != -1) {
        m_srcActivity->setReceiver(m_pendingReceiver);
        m_pendingReceiver = -1;
        m_srcActivity->sendAs(12);
    }
}

void CGWavePlayerDevImpl::processWavePlayStarted()
{
    CHBTrace trace(&traceWavePlayer);
    if (!transitTo(15))
        trace.warning(sLocked, m_instanceId);
    switch (m_nextState) {
    case 12:
        if (!transitTo(17))
            trace.warning(sLocked, m_instanceId);
        break;
    case 21:
        sendMOSTPlayState(15);
        break;
    default:
        sendMOSTPlayState(15);
        break;
    }
}
