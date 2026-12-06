/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo traceTrigger __asm__("d_09cfc71c");

struct FSMSub {
    char m_0[40];
    int m_state;
    int m_inAction;
};

class FSMBase {
public:
    void trigger0881bdd8(const int &ev) __asm__("FUN_0881bdd8");
    int isInState(int s) __asm__("FUN_0881a738");
    void transition(int p, int f, int t) __asm__("FUN_0881a85c");

private:
    char m_0[124];
    FSMSub m_sub;
};

extern const char msgFmt0881bdd8[] __asm__("s_09656bdc");
extern const char nameA0881bdd8[] __asm__("s_09656c18");
extern const char nameB0881bdd8[] __asm__("s_09656c18");
extern const char file0881bdd8[] __asm__("s_09656800");
extern const char msgIllegal0881bdd8[] __asm__("s_096568dc");
extern const char class0881bdd8[] __asm__("s_09656910");
extern const char msgNotProc0881bdd8[] __asm__("s_0965691c");
extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881bdd8(const int &ev)
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881bdd8, nameA0881bdd8);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2420, file0881bdd8);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881bdd8, class0881bdd8, nameB0881bdd8);
        hbErrorMsg(2423, file0881bdd8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (ev == 1 && isInState(22)) {
                transition(21, 22, 24);
            } else if (ev == 0 && isInState(22)) {
                transition(21, 22, 26);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881bdd8, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
