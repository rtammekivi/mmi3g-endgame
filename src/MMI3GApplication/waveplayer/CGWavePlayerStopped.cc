/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStopped __asm__("d_09cdffa4");
extern const char sNoTransit[] __asm__("s_0955a18c");
extern const char sWrongAction[] __asm__("s_0955a1d8");
extern const char sIllegalTransition[] __asm__("s_0955a228");

void CGWavePlayerStopped::processWavePlay(SMOSTMessage *const msg)
{
    CHBTrace trace(&traceStopped);
    const SMOSTHeader &header = msg->header;
    if (msg->opType() == OP_GET) {
        sendMOSTState();
    } else if (msg->opType() == OP_SET || msg->opType() == OP_SETGET) {
        if (msg->opType() == OP_SETGET) {
            int sender = header.sender;
            wavePlay()->setReceiver(sender);
        }
        switch (wavePlay()->action()) {
        case ACTION_PLAY:
            m_player->savePlayState();
            if (m_player->transitTo(STATE_REQUEST_PLAY) != 1)
                trace.warning(sNoTransit, m_player->stateName(STATE_REQUEST_PLAY));
            break;
        case ACTION_STOP:
        case ACTION_PAUSE:
        case ACTION_ABORT:
            sendMOSTState();
            break;
        default:
            wavePlay()->setOpType(3);
            wavePlay()->send();
            trace.warning(sWrongAction);
            break;
        }
    } else if (msg->opType() == OP_STARTRESULT && msg->funcId() == 0x103) {
        switch (srcActivity()->activity()) {
        case ACTION_STOP:
        case ACTION_PAUSE:
            sendMOSTState();
            break;
        case ACTION_PLAY:
            m_player->savePlayState();
            if (m_player->transitTo(STATE_REQUEST_PLAY) != 1)
                trace.warning(sNoTransit, m_player->stateName(STATE_REQUEST_PLAY));
            break;
        default:
            srcActivity()->setOpType(6);
            srcActivity()->setErrorInfo(2);
            srcActivity()->sendAs(15);
            break;
        }
    }
}

CGWavePlayerState *CGWavePlayerStopped::transitTo(int state)
{
    CHBTrace trace(&traceStopped);
    if (state == STATE_REQUEST_PLAY) {
        exit();
        return m_player->getState(STATE_REQUEST_PLAY);
    }
    trace.error(sIllegalTransition, m_player->stateName(state));
    return this;
}
