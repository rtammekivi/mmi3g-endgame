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
    void call27() { ((void (*)(Handler *))vt[27])(this); }
    void call29() { ((void (*)(Handler *))vt[29])(this); }
    void call30() { ((void (*)(Handler *))vt[30])(this); }
    void call39() { ((void (*)(Handler *))vt[39])(this); }
    void call41() { ((void (*)(Handler *))vt[41])(this); }
};

class FSMBase {
public:
    void trigger0881aef8() __asm__("FUN_0881aef8");
    void trigger0881ad24() __asm__("FUN_0881ad24");
    void trigger0881ab54() __asm__("FUN_0881ab54");
    int isInState(int s) __asm__("FUN_0881a738");
    void transition(int p, int f, int t) __asm__("FUN_0881a85c");
    void exitState(int s) __asm__("FUN_0881a774");
    void enterState(int s) __asm__("FUN_0881a4d8");

private:
    char m_0[32];
    Handler *m_h;
    char m_36[4];
    int m_40;
    char m_44[44];
    int m_88;
    char m_92[32];
    FSMSub m_sub;
};

extern const char msgFmt[] __asm__("s_09656888");
extern const char file[] __asm__("s_09656800");
extern const char msgIllegal[] __asm__("s_096568dc");
extern const char class_[] __asm__("s_09656910");
extern const char msgNotProc[] __asm__("s_0965691c");
extern const char msgAct[] __asm__("s_09656860");
extern const char sC[] __asm__("s_09656570");
extern const char sC2[] __asm__("s_09656660");
extern const char *const stateNames[] __asm__("d_096570c8");
extern const char sA[] __asm__("s_09656794");
extern const char sB[] __asm__("s_09656580");
extern const char sD[] __asm__("s_0965666c");
extern const char sE[] __asm__("s_096566bc");
extern const char sF[] __asm__("s_09656688");
extern const char sG[] __asm__("s_096566e0");
extern const char sH[] __asm__("s_096566d4");

extern const char nameA0881aef8[] __asm__("s_0965696c");
extern const char nameB0881aef8[] __asm__("s_09656980");
void FSMBase::trigger0881aef8()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt, nameA0881aef8);
    if (m_sub.m_state == 31) {
        hbAssertFailed(3017, file);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal, class_, nameB0881aef8);
        hbErrorMsg(3020, file, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(27)) {
                trace.info(msgAct, sA, sB, sC);
                exitState(27);
                m_h->call39();
                enterState(2);
                m_40 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA0881ad24[] __asm__("s_09656938");
extern const char nameB0881ad24[] __asm__("s_0965694c");
void FSMBase::trigger0881ad24()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt, nameA0881ad24);
    if (m_sub.m_state == 31) {
        hbAssertFailed(3074, file);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal, class_, nameB0881ad24);
        hbErrorMsg(3077, file, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(28)) {
                transition(27, 28, 29);
            } else if (isInState(14)) {
                trace.info(msgAct, sD, sE, sC2);
                exitState(14);
                m_h->call27();
                enterState(17);
                m_88 = 17;
            } else if (isInState(15)) {
                trace.info(msgAct, sF, sG, sC2);
                exitState(15);
                m_h->call29();
                enterState(19);
                m_88 = 19;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA0881ab54[] __asm__("s_096568a4");
extern const char nameB0881ab54[] __asm__("s_096568bc");
void FSMBase::trigger0881ab54()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt, nameA0881ab54);
    if (m_sub.m_state == 31) {
        hbAssertFailed(3162, file);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal, class_, nameB0881ab54);
        hbErrorMsg(3165, file, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(28)) {
                transition(27, 28, 30);
            } else if (isInState(14)) {
                trace.info(msgAct, sD, sH, sC2);
                exitState(14);
                m_h->call41();
                enterState(18);
                m_88 = 18;
            } else if (isInState(15)) {
                trace.info(msgAct, sF, sH, sC2);
                exitState(15);
                m_h->call30();
                enterState(18);
                m_88 = 18;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
