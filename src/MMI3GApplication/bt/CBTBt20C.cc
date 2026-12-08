/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

class FSMAct {
public:
    virtual void s0();
    virtual void s1();
    virtual void act2(int a);
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void act7(int a);
    virtual void act8(int a);
    virtual void act9();
};

class FSM20C {
public:
    void trigger08972d7c() __asm__("FUN_08972d7c");
    void trigger08972eb0(int a) __asm__("FUN_08972eb0");
    void trigger08973704(int a) __asm__("FUN_08973704");
    void setX08973098(int v) __asm__("FUN_08973098");
    void trigger08973530(int a) __asm__("FUN_08973530");
    void setX08972b74(int v) __asm__("FUN_08972b74");
    void setX089730cc(int v) __asm__("FUN_089730cc");
    int isInState(int s) __asm__("FUN_08972b3c");

private:
    char m_0[16];
    FSMAct *m_10;
    int m_14;
    int m_18;
    int m_1c;
    char m_20[16];
    int m_state;
    int m_inAction;
};

extern const CHBTraceInfo trace08972d7c __asm__("d_09d05f88");
extern const char *const stateNames[] __asm__("d_096f1c2c");
extern const char msgFmt08972d7c[] __asm__("s_096f1980");
extern const char nameA08972d7c[] __asm__("s_096f1998");
extern const char file08972d7c[] __asm__("s_096f1944");
extern const char msgIllegal08972d7c[] __asm__("s_096f19ac");
extern const char class08972d7c[] __asm__("s_096f19e0");
extern const char msgAct08972d7c[] __asm__("s_096f19f4");
extern const char actA08972d7c[] __asm__("s_096f1920");
extern const char actB08972d7c[] __asm__("s_096f1904");
extern const char msgNotProc08972d7c[] __asm__("s_096f1a1c");

void FSM20C::trigger08972d7c()
{
    CHBTrace trace(&trace08972d7c);
    trace.info(msgFmt08972d7c, nameA08972d7c);
    if (m_state == 6) {
        hbAssertFailed(450, file08972d7c);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08972d7c, class08972d7c, nameA08972d7c);
        hbErrorMsg(453, file08972d7c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(msgAct08972d7c, actA08972d7c, actA08972d7c, actB08972d7c);
                m_10->act9();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08972d7c, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08972eb0 __asm__("d_09d05f88");
extern const char nameA08972eb0[] __asm__("s_096f1a38");

void FSM20C::trigger08972eb0(int a)
{
    CHBTrace trace(&trace08972eb0);
    trace.info(msgFmt08972d7c, nameA08972eb0);
    if (m_state == 6) {
        hbAssertFailed(398, file08972d7c);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08972d7c, class08972d7c, nameA08972eb0);
        hbErrorMsg(401, file08972d7c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(msgAct08972d7c, actA08972d7c, actA08972d7c, actB08972d7c);
                m_10->act8(a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08972d7c, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA08973704[] __asm__("s_096f1ba0");
extern const char msgActA08973704[] __asm__("s_096f18f4");
extern const char msgActB08973704[] __asm__("s_096f18e4");
extern const char msgActC08973704[] __asm__("s_096f1904");

void FSM20C::trigger08973704(int a)
{
    CHBTrace trace(&trace08972d7c);
    trace.info(msgFmt08972d7c, nameA08973704);
    if (m_state == 6) {
        hbAssertFailed(146, file08972d7c);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08972d7c, class08972d7c, nameA08973704);
        hbErrorMsg(149, file08972d7c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(msgAct08972d7c, msgActA08973704, msgActA08973704, msgActB08973704);
                m_10->act2(a);
                setX08973098(0);
            } else if (isInState(2)) {
                trace.info(msgAct08972d7c, msgActC08973704, msgActC08973704, msgActB08973704);
                m_10->act2(a);
                setX08973098(0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08972d7c, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA08973530[] __asm__("s_096f1b2c");
extern const char msgActA08973530[] __asm__("s_096f1928");

void FSM20C::trigger08973530(int a)
{
    CHBTrace trace(&trace08972d7c);
    trace.info(msgFmt08972d7c, nameA08973530);
    if (m_state == 6) {
        hbAssertFailed(341, file08972d7c);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08972d7c, class08972d7c, nameA08973530);
        hbErrorMsg(344, file08972d7c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(msgAct08972d7c, msgActA08973530, actA08972d7c, actB08972d7c);
                setX08972b74(5);
                m_10->act7(a);
                setX089730cc(4);
                m_1c = 4;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08972d7c, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}
