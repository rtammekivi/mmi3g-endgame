/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace084209b0 __asm__("d_09cdb51c");
extern const char name084209b0[] __asm__("s_0950d410");
extern const char name2084209b0[] __asm__("s_0950d410");
extern const char file084209b0[] __asm__("s_0950c9d0");
extern const char msgIllegal084209b0[] __asm__("s_0950ca7c");
extern const char class084209b0[] __asm__("s_0950cab0");
extern const char msgNotProc084209b0[] __asm__("s_0950cac4");
extern const char msgFmt084209b0[] __asm__("s_0950ca54");
extern const char *const stateNames084209b0[] __asm__("d_0950d61c");
extern const char sA084209b0[] __asm__("s_0950c8f0");
extern const char sB084209b0[] __asm__("s_0950c8bc");
extern const char msgAct084209b0[] __asm__("s_0950ca2c");

struct Sub084209b0 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T084209b0 {
public:
    char m_0[4];
    char *m_owner;
    char m_1[56];
    Sub084209b0 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_084209b0");
};

void T084209b0::trigger()
{
    CHBTrace trace(&trace084209b0);
    trace.info(msgFmt084209b0, name084209b0);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1247, file084209b0);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal084209b0, class084209b0, name2084209b0);
        hbErrorMsg(1250, file084209b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(6)) {
                trace.info(msgAct084209b0, sA084209b0, sA084209b0, sB084209b0);
                (*(void (**)(char *))(*(char **)m_owner + 68))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc084209b0, stateNames084209b0[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08420af4 __asm__("d_09cdb51c");
extern const char name08420af4[] __asm__("s_0950d428");
extern const char name208420af4[] __asm__("s_0950d428");
extern const char file08420af4[] __asm__("s_0950c9d0");
extern const char msgIllegal08420af4[] __asm__("s_0950ca7c");
extern const char class08420af4[] __asm__("s_0950cab0");
extern const char msgNotProc08420af4[] __asm__("s_0950cac4");
extern const char msgFmt08420af4[] __asm__("s_0950ca54");
extern const char *const stateNames08420af4[] __asm__("d_0950d61c");
extern const char sA08420af4[] __asm__("s_0950c8f0");
extern const char sB08420af4[] __asm__("s_0950c8bc");
extern const char msgAct08420af4[] __asm__("s_0950ca2c");

struct Sub08420af4 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08420af4 {
public:
    char m_0[4];
    char *m_owner;
    char m_1[56];
    Sub08420af4 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_08420af4");
};

void T08420af4::trigger()
{
    CHBTrace trace(&trace08420af4);
    trace.info(msgFmt08420af4, name08420af4);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1195, file08420af4);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08420af4, class08420af4, name208420af4);
        hbErrorMsg(1198, file08420af4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(6)) {
                trace.info(msgAct08420af4, sA08420af4, sA08420af4, sB08420af4);
                (*(void (**)(char *))(*(char **)m_owner + 64))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08420af4, stateNames08420af4[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

