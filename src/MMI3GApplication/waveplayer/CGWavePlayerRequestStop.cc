/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceRequestStop __asm__("d_09cdff68");
extern const char sOnOurWay[] __asm__("s_095594cc");
extern const char sNoTransit[] __asm__("s_0955952c");
extern const char sWrongAction[] __asm__("s_0955957c");
extern const char sWrongActivity[] __asm__("s_095595d0");
extern const char sNoPreviousSetUp[] __asm__("s_09559628");
extern const char sSetUpState[] __asm__("s_0955969c");
extern const char sNoPreviousSynth[] __asm__("s_095596ec");
extern const char sSynthState[] __asm__("s_09559768");

void CGWavePlayerRequestStop::processWavePlay(SMOSTMessage *msg)
{
    CHBTrace trace(&traceRequestStop);
    trace.info(sOnOurWay);
    if (msg->opType() == OP_SETGET || msg->opType() == OP_SET || msg->opType() == OP_STARTRESULT) {
        m_player->processWaveReAction(msg);
        const SMOSTHeader &header = msg->header;
        if (msg->opType() == OP_SETGET)
            m_player->addReceiver(header.sender);
        if (msg->opType() != OP_STARTRESULT) {
            switch (wavePlay()->action()) {
            case ACTION_PLAY:
                m_player->savePlayState();
                if (m_player->transitTo(STATE_REQUEST_PLAY) != 1)
                    trace.warning(sNoTransit, m_player->stateName(STATE_REQUEST_PLAY));
                break;
            case ACTION_STOP:
            case ACTION_PAUSE:
            case ACTION_ABORT:
                break;
            default:
                wavePlay()->setOpType(3);
                wavePlay()->send();
                trace.warning(sWrongAction);
                break;
            }
        } else {
            switch (srcActivity()->activity()) {
            case ACTION_PLAY:
                m_player->savePlayState();
                if (m_player->transitTo(STATE_REQUEST_PLAY) != 1)
                    trace.warning(sNoTransit, m_player->stateName(STATE_REQUEST_PLAY));
                break;
            case ACTION_STOP:
            case ACTION_PAUSE:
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
}

void CGWavePlayerRequestStop::processWaveSetUp(SMOSTMessage *msg)
{
    CHBTrace trace(&traceRequestStop);
    if (!m_previous) {
        trace.error(sNoPreviousSetUp);
        m_player->processWaveSetUpNext(msg);
    } else {
        switch (m_previous->id()) {
        case STATE_PAUSED:
        case STATE_PLAYING:
            m_player->processWaveSetUpNext(msg);
            break;
        case STATE_ABORTED:
            m_player->processWaveSetUpCurrent(msg);
            break;
        default:
            trace.error(sSetUpState, m_player->stateName(m_previous->id()));
            m_player->processWaveSetUpNext(msg);
            break;
        }
    }
}

void CGWavePlayerRequestStop::processWaveSynthesizer(SMOSTMessage *msg)
{
    CHBTrace trace(&traceRequestStop);
    if (!m_previous) {
        trace.error(sNoPreviousSynth);
        m_player->processWaveSynthesizerNext(msg);
    } else {
        switch (m_previous->id()) {
        case STATE_PAUSED:
        case STATE_PLAYING:
            m_player->processWaveSynthesizerNext(msg);
            break;
        case STATE_ABORTED:
            m_player->processWaveSynthesizerCurrent(msg);
            break;
        default:
            trace.error(sSynthState, m_player->stateName(m_previous->id()));
            m_player->processWaveSynthesizerNext(msg);
            break;
        }
    }
}

CGWavePlayerState *CGWavePlayerRequestStop::transitTo(int state)
{
    switch (state) {
    case STATE_STOPPED:
        exit();
        return m_player->getState(STATE_STOPPED);
    case STATE_REQUEST_PLAY:
        exit();
        return m_player->getState(STATE_REQUEST_PLAY);
    default:
        return this;
    }
}
