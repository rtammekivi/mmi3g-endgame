/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 sprintf=0x0804bf58 */
#pragma interface
#include "CHBTrace.h"
#include "CPMMETracksessionManager.h"

extern const CHBTraceInfo t0879089c __asm__("d_09cf8d9c");
extern const char m0879089ca[] __asm__("s_095f7524");
extern const char m0879089cb[] __asm__("s_095f754c");
extern const char m0879089cc[] __asm__("s_095f7570");
extern const char m0879089cd[] __asm__("s_095f759c");
extern const char m0879089ce[] __asm__("s_095f75cc");
const char *playStateName0879089c(int state) __asm__("FUN_08f75518");
int sessionStateFromPlayState0879089c(int state) __asm__("FUN_087adb58");
const char *name0879089c(int v) __asm__("FUN_08790838");
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int TraceEvent0879089c(int code, ...) __asm__("FUN_0804b9c4");

struct Player0879089c {
    char m_pad[104];
    CPlayerStatus m_status;
    char m_pad2[0x124 - 104 - sizeof(CPlayerStatus)];
    int m_124;
};

struct Cls0879089c {
    int state() __asm__("FUN_0879089c");
    char m_pad[16];
    char *m_10;
    Player0879089c *m_14;
};

int Cls0879089c::state()
{
    int state = 0;
    CHBTrace trace(&t0879089c);
    if (m_14->m_124 == 2) {
        CPlayerStatus status(m_14->m_status);
        if (trace.isEnabled(64))
            trace.debug(m0879089ca, playStateName0879089c(status.m_state), status.m_state);
        state = sessionStateFromPlayState0879089c(status.m_state);
        if (state == 3) {
            int *fc = (int *)(m_10 + 0xfc);
            if (fc[12] == 2) {
                int mode = *fc;
                trace.info(m0879089cb, name0879089c(mode));
                if ((unsigned)(mode - 3) <= 1)
                    state = 10;
            } else {
                trace.warning(m0879089cc);
            }
        }
    } else {
        trace.info(m0879089cd);
    }
    char text[200];
    sprintf(text, m0879089ce, sessionStateName(state));
    TraceEvent0879089c(0x30000020, 501, text);
    return state;
}
