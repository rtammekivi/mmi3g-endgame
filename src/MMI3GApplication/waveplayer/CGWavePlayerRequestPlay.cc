/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceRequestPlay __asm__("d_09cdff90");
extern const char sNoPreviousSetUp[] __asm__("s_09559b20");
extern const char sSetUpState[] __asm__("s_09559b94");
extern const char sNoPreviousSynth[] __asm__("s_09559be4");
extern const char sSynthState[] __asm__("s_09559c60");
extern const char sNoPreviousFinish[] __asm__("s_09559cb4");
extern const char sFinishNoTrigger[] __asm__("s_09559d0c");
extern const char sFinishLocked[] __asm__("s_09559d64");
extern const char sFinishWhy[] __asm__("s_09559dbc");
extern const char sEntryNoTrigger[] __asm__("s_09559e10");
extern const char sEntryLocked[] __asm__("s_09559e58");
extern const char sEntryPaused[] __asm__("s_09559ea0");
extern const char sEntryIllegal[] __asm__("s_09559f0c");
extern const char sOnOurWay[] __asm__("s_09559fbc");
extern const char sLocked[] __asm__("s_0955a01c");
extern const char sWrongAction[] __asm__("s_0955a06c");
extern const char sWrongActivity[] __asm__("s_0955a0c0");

void CGWavePlayerRequestPlay::processWavePlay(SMOSTMessage *msg)
{
    CHBTrace trace(&traceRequestPlay);
    trace.info(sOnOurWay);
    if (msg->opType() == OP_SETGET || msg->opType() == OP_SET || msg->opType() == OP_STARTRESULT) {
        m_player->processWaveReAction(msg);
        const SMOSTHeader &header = msg->header;
        if (msg->opType() == OP_SETGET)
            m_player->addReceiver(header.sender);
        if (msg->opType() != OP_STARTRESULT) {
            switch (wavePlay()->action()) {
            case ACTION_STOP:
            case ACTION_PAUSE:
            case ACTION_ABORT:
                if (!m_player->transitTo(STATE_REQUEST_STOP))
                    trace.warning(sLocked);
                else
                    m_player->restorePlayState();
                break;
            case ACTION_PLAY:
                break;
            default:
                wavePlay()->setOpType(3);
                wavePlay()->send();
                trace.warning(sWrongAction);
                break;
            }
        } else {
            switch (srcActivity()->activity()) {
            case ACTION_STOP:
            case ACTION_PAUSE:
                if (!m_player->transitTo(STATE_REQUEST_STOP))
                    trace.warning(sLocked);
                else
                    m_player->restorePlayState();
                break;
            case ACTION_PLAY:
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

void CGWavePlayerRequestPlay::processWaveSetUp(SMOSTMessage *msg)
{
    CHBTrace trace(&traceRequestPlay);
    if (!m_previous) {
        trace.error(sNoPreviousSetUp);
        m_player->processWaveSetUpNext(msg);
    } else {
        switch (m_previous->id()) {
        case STATE_STOPPED:
            m_player->processWaveSetUpCurrent(msg);
            break;
        case STATE_PAUSED:
            m_player->processWaveSetUpNext(msg);
            break;
        default:
            trace.error(sSetUpState, m_player->stateName(m_previous->id()));
            m_player->processWaveSetUpNext(msg);
            break;
        }
    }
}

void CGWavePlayerRequestPlay::processWaveSynthesizer(SMOSTMessage *msg)
{
    CHBTrace trace(&traceRequestPlay);
    if (!m_previous) {
        trace.error(sNoPreviousSynth);
        m_player->processWaveSynthesizerNext(msg);
    } else {
        switch (m_previous->id()) {
        case STATE_STOPPED:
            m_player->processWaveSynthesizerCurrent(msg);
            break;
        case STATE_PAUSED:
            m_player->processWaveSynthesizerNext(msg);
            break;
        default:
            trace.error(sSynthState, m_player->stateName(m_previous->id()));
            m_player->processWaveSynthesizerNext(msg);
            break;
        }
    }
}

void CGWavePlayerRequestPlay::processWavePlayFinish(int reason)
{
    CHBTrace trace(&traceRequestPlay);
    m_player->processWavePlayFinish(reason);
    if (!m_previous) {
        trace.error(sNoPreviousFinish);
    } else if (m_previous->id() == STATE_REQUEST_STOP) {
        if (!m_player->triggerSendPlayToHW()) {
            trace.warning(sFinishNoTrigger);
            if (!m_player->transitTo(STATE_REQUEST_STOP))
                trace.warning(sFinishLocked);
        }
    } else {
        trace.info(sFinishWhy);
    }
}

void CGWavePlayerRequestPlay::entry(CGWavePlayerState *previous)
{
    CHBTrace trace(&traceRequestPlay);
    switch (previous->id()) {
    case STATE_STOPPED:
        if (!m_player->triggerSendPlayToHW()) {
            trace.warning(sEntryNoTrigger);
            if (!m_player->transitTo(STATE_STOPPED))
                trace.warning(sEntryLocked);
        }
        m_previous = previous;
        break;
    case STATE_PAUSED:
        trace.warning(sEntryPaused);
        break;
    case STATE_REQUEST_STOP:
        m_previous = previous;
        break;
    case STATE_REQUEST_PLAY:
        break;
    default:
        trace.error(sEntryIllegal);
        break;
    }
}

CGWavePlayerState *CGWavePlayerRequestPlay::transitTo(int state)
{
    switch (state) {
    case STATE_PLAYING:
        exit();
        return m_player->getState(STATE_PLAYING);
    case STATE_STOPPED:
        exit();
        return m_player->getState(STATE_STOPPED);
    case STATE_REQUEST_STOP:
        exit();
        return m_player->getState(STATE_REQUEST_STOP);
    default:
        return this;
    }
}
