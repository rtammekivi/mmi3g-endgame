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
    void call6() { ((void (*)(Handler *))vt[6])(this); }
    void call7() { ((void (*)(Handler *))vt[7])(this); }
};

class FSMBase {
public:
    void trigger0881bf30() __asm__("FUN_0881bf30");
    int isInState(int s) __asm__("FUN_0881a738");
    void transition(int p, int f, int t) __asm__("FUN_0881a85c");
    void exitState(int s) __asm__("FUN_0881a774");
    void enterState(int s) __asm__("FUN_0881a4d8");

private:
    char m_0[32];
    Handler *m_h;
    char m_36[4];
    int m_40;
    char m_44[80];
    FSMSub m_sub;
};

extern const char msgFmt0881bf30[] __asm__("s_09656bdc");
extern const char nameA0881bf30[] __asm__("s_09656c54");
extern const char file0881bf30[] __asm__("s_09656800");
extern const char msgIllegal0881bf30[] __asm__("s_096568dc");
extern const char class0881bf30[] __asm__("s_09656910");
extern const char msgNotProc0881bf30[] __asm__("s_0965691c");
extern const char msgAct0881bf30[] __asm__("s_09656860");
extern const char sA[] __asm__("s_09656648");
extern const char sB[] __asm__("s_096566ec");
extern const char sC[] __asm__("s_09656570");
extern const char sD[] __asm__("s_096565a0");
extern const char sE[] __asm__("s_09656564");
extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881bf30()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881bf30, nameA0881bf30);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2243, file0881bf30);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881bf30, class0881bf30, nameA0881bf30);
        hbErrorMsg(2246, file0881bf30, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(1, 2, 13);
            } else if (isInState(12)) {
                trace.info(msgAct0881bf30, sA, sB, sC);
                exitState(12);
                m_h->call7();
                enterState(20);
                m_40 = 20;
            } else if (isInState(4)) {
                trace.info(msgAct0881bf30, sD, sB, sC);
                exitState(4);
                m_h->call7();
                enterState(20);
                m_40 = 20;
            } else if (isInState(1)) {
                trace.info(msgAct0881bf30, sC, sC, sE);
                m_h->call6();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881bf30, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
