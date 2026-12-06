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

struct Handler {
    void **vt;
    void call8() { ((void (*)(Handler *))vt[8])(this); }
};

class FSMBase {
public:
    void trigger0881b81c() __asm__("FUN_0881b81c");
    int isInState(int s) __asm__("FUN_0881a738");

private:
    char m_0[32];
    Handler *m_h;
    char m_36[88];
    FSMSub m_sub;
};

extern const char msgFmt0881b81c[] __asm__("s_09656888");
extern const char nameA0881b81c[] __asm__("s_09656abc");
extern const char nameB0881b81c[] __asm__("s_09656ac4");
extern const char file0881b81c[] __asm__("s_09656800");
extern const char msgIllegal0881b81c[] __asm__("s_096568dc");
extern const char class0881b81c[] __asm__("s_09656910");
extern const char msgNotProc0881b81c[] __asm__("s_0965691c");
extern const char msgAct0881b81c[] __asm__("s_09656860");
extern const char actA0881b81c[] __asm__("s_096565a0");
extern const char actB0881b81c[] __asm__("s_09656570");
extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b81c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b81c, nameA0881b81c);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2651, file0881b81c);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b81c, class0881b81c, nameB0881b81c);
        hbErrorMsg(2654, file0881b81c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(msgAct0881b81c, actA0881b81c, actA0881b81c, actB0881b81c);
                m_h->call8();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881b81c, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
