/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 sprintf=0x0804bf58 */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo tracePlaybackState __asm__("d_09cf8890");
extern const char sPlaystate[] __asm__("s_095f0714");
extern const char sUnsupportedPlaystate[] __asm__("s_095f0734");
extern const char sPresCtrlPlaystate[] __asm__("s_095f0768");

const char *playStateName(int state) __asm__("FUN_08f75518");
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");
enum { TRACE_EVENT_USER_STRING = 0x30000020, TRACE_EVENT_PRESCTRL = 501 };

int CPIPodPlayerPresCtrl::playbackState()
{
    int state = 0;
    CHBTrace trace(&tracePlaybackState);
    if (m_player->m_124 == 2) {
        CPlayerStatus status(m_player->m_status);
        if (trace.isEnabled(64))
            trace.debug(sPlaystate, status.m_state, playStateName(status.m_state));
        switch (status.m_state) {
        case 0:
            state = 3;
            break;
        case 1:
            state = 5;
            break;
        case 2:
            state = 4;
            break;
        case 3:
            state = 8;
            break;
        case 4:
            state = 9;
            break;
        case 5:
            state = 6;
            break;
        case 6:
            state = 7;
            break;
        default:
            trace.warning(sUnsupportedPlaystate, status.m_state);
            break;
        }
    }
    char text[200];
    sprintf(text, sPresCtrlPlaystate, sessionStateName(state));
    TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, text);
    return state;
}
