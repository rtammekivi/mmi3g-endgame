/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CGWavePlayerPlayStates15processWavePlayEP12SMOSTMessage=0x085514a8 */
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePlayStates __asm__("d_09cdffb8");
extern const char sIllegalAction[] __asm__("s_0955a54c");
extern const char sNoProperState[] __asm__("s_0955a594");
extern const char sShouldPlay[] __asm__("s_0955a5ec");
extern const char sShouldStop[] __asm__("s_0955a638");
extern const char sShouldPause[] __asm__("s_0955a684");
extern const char sShouldAbort[] __asm__("s_0955a6d4");

void CGWavePlayerPlayStates::processWavePlay(SMOSTMessage *msg)
{
    CHBTrace trace(&tracePlayStates);
    trace.error(sIllegalAction, m_player->stateName(id()));
    if (msg->opType() == OP_GET)
        trace.warning(sNoProperState);
    if (msg->opType() == OP_SET || msg->opType() == OP_SETGET) {
        switch (wavePlay()->action()) {
        case ACTION_PLAY:
            trace.warning(sShouldPlay, m_player->stateName(id()));
            break;
        case ACTION_STOP:
            trace.warning(sShouldStop, m_player->stateName(id()));
            break;
        case ACTION_PAUSE:
            trace.warning(sShouldPause, m_player->stateName(id()));
            break;
        case ACTION_ABORT:
            trace.warning(sShouldAbort, m_player->stateName(id()));
            break;
        }
    }
}

int CGWavePlayerStateMachine::transitTo(int state)
{
    int changed = 0;
    CGWavePlayerState *previous = m_current;
    m_current = this->state()->transitTo(state);
    if (m_current != previous) {
        changed = 1;
        this->state()->entry(previous);
    }
    return changed;
}
