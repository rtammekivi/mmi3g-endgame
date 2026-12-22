/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePlaying __asm__("d_09cdff7c");
extern const char sNoTransit[] __asm__("s_095598a4");
extern const char sWrongAction[] __asm__("s_095598f0");
extern const char sWrongActivity[] __asm__("s_09559940");
extern const char sTransitRequestStop[] __asm__("s_095599e8");
extern const char sMappedToStopped[] __asm__("s_09559a24");
extern const char sIllegalTransition[] __asm__("s_09559a68");

void CGWavePlayerPlaying::processWavePlay(SMOSTMessage *const msg)
{
    CHBTrace trace(&tracePlaying);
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
            sendMOSTState();
            break;
        case ACTION_STOP:
        case ACTION_PAUSE:
        case ACTION_ABORT:
            m_player->savePlayState();
            if (m_player->transitTo(STATE_REQUEST_STOP) == 1)
                m_player->restorePlayState();
            else
                trace.warning(sNoTransit, m_player->stateName(STATE_REQUEST_STOP));
            break;
        default:
            wavePlay()->setOpType(3);
            wavePlay()->send();
            trace.warning(sWrongAction);
            break;
        }
    } else if (msg->opType() == OP_STARTRESULT && msg->funcId() == 0x103) {
        switch (srcActivity()->activity()) {
        case ACTION_PLAY:
            sendMOSTState();
            break;
        case ACTION_STOP:
        case ACTION_PAUSE:
            m_player->savePlayState();
            if (m_player->transitTo(STATE_REQUEST_STOP) == 1)
                m_player->restorePlayState();
            else
                trace.warning(sNoTransit, m_player->stateName(STATE_REQUEST_STOP));
            break;
        default:
            srcActivity()->setOpType(6);
            srcActivity()->setErrorInfo(2);
            srcActivity()->sendAs(15);
            trace.warning(sWrongActivity);
            break;
        }
    }
}

CGWavePlayerState *CGWavePlayerPlaying::transitTo(int state)
{
    CHBTrace trace(&tracePlaying);
    switch (state) {
    case STATE_REQUEST_STOP:
        trace.info(sTransitRequestStop);
        return m_player->getState(STATE_REQUEST_STOP);
    case 18:
    case STATE_REQUEST_ABORT:
        trace.info(sMappedToStopped);
        return m_player->getState(STATE_REQUEST_STOP);
    default:
        trace.error(sIllegalTransition, m_player->stateName(state));
        return this;
    }
}
