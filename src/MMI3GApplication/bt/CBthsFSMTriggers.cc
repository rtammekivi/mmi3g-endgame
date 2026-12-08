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
    void trigger0881b060() __asm__("FUN_0881b060");
    void trigger0881b18c() __asm__("FUN_0881b18c");
    void trigger0881b2b8() __asm__("FUN_0881b2b8");
    void trigger0881b3e4() __asm__("FUN_0881b3e4");
    void trigger0881b510() __asm__("FUN_0881b510");
    void trigger0881b63c() __asm__("FUN_0881b63c");
    void trigger0881b72c() __asm__("FUN_0881b72c");
    void trigger0881ba48() __asm__("FUN_0881ba48");
    void trigger0881bb38() __asm__("FUN_0881bb38");
    void trigger0881bcb0() __asm__("FUN_0881bcb0");
    void trigger0881c2a0() __asm__("FUN_0881c2a0");
    void trigger0881c3c8() __asm__("FUN_0881c3c8");
    void trigger0881d6cc() __asm__("FUN_0881d6cc");
    void trigger0881d7b8() __asm__("FUN_0881d7b8");
    int isInState(int s) __asm__("FUN_0881a738");
    void transition(int p, int f, int t) __asm__("FUN_0881a85c");

private:
    char m_0[124];
    FSMSub m_sub;
};

extern const char msgFmt0881b060[] __asm__("s_09656888");
extern const char nameA0881b060[] __asm__("s_096569a0");
extern const char nameB0881b060[] __asm__("s_096569b8");
extern const char file0881b060[] __asm__("s_09656800");
extern const char msgIllegal0881b060[] __asm__("s_096568dc");
extern const char class0881b060[] __asm__("s_09656910");
extern const char msgNotProc0881b060[] __asm__("s_0965691c");
extern const char msgFmt0881b18c[] __asm__("s_09656888");
extern const char nameA0881b18c[] __asm__("s_096569d8");
extern const char nameB0881b18c[] __asm__("s_096569e8");
extern const char file0881b18c[] __asm__("s_09656800");
extern const char msgIllegal0881b18c[] __asm__("s_096568dc");
extern const char class0881b18c[] __asm__("s_09656910");
extern const char msgNotProc0881b18c[] __asm__("s_0965691c");
extern const char msgFmt0881b2b8[] __asm__("s_09656888");
extern const char nameA0881b2b8[] __asm__("s_09656a04");
extern const char nameB0881b2b8[] __asm__("s_09656a14");
extern const char file0881b2b8[] __asm__("s_09656800");
extern const char msgIllegal0881b2b8[] __asm__("s_096568dc");
extern const char class0881b2b8[] __asm__("s_09656910");
extern const char msgNotProc0881b2b8[] __asm__("s_0965691c");
extern const char msgFmt0881b3e4[] __asm__("s_09656888");
extern const char nameA0881b3e4[] __asm__("s_09656a2c");
extern const char nameB0881b3e4[] __asm__("s_09656a38");
extern const char file0881b3e4[] __asm__("s_09656800");
extern const char msgIllegal0881b3e4[] __asm__("s_096568dc");
extern const char class0881b3e4[] __asm__("s_09656910");
extern const char msgNotProc0881b3e4[] __asm__("s_0965691c");
extern const char msgFmt0881b510[] __asm__("s_09656888");
extern const char nameA0881b510[] __asm__("s_09656a50");
extern const char nameB0881b510[] __asm__("s_09656a5c");
extern const char file0881b510[] __asm__("s_09656800");
extern const char msgIllegal0881b510[] __asm__("s_096568dc");
extern const char class0881b510[] __asm__("s_09656910");
extern const char msgNotProc0881b510[] __asm__("s_0965691c");
extern const char msgFmt0881b63c[] __asm__("s_09656888");
extern const char nameA0881b63c[] __asm__("s_09656a70");
extern const char nameB0881b63c[] __asm__("s_09656a80");
extern const char file0881b63c[] __asm__("s_09656800");
extern const char msgIllegal0881b63c[] __asm__("s_096568dc");
extern const char class0881b63c[] __asm__("s_09656910");
extern const char msgNotProc0881b63c[] __asm__("s_0965691c");
extern const char msgFmt0881b72c[] __asm__("s_09656888");
extern const char nameA0881b72c[] __asm__("s_09656a98");
extern const char nameB0881b72c[] __asm__("s_09656aa4");
extern const char file0881b72c[] __asm__("s_09656800");
extern const char msgIllegal0881b72c[] __asm__("s_096568dc");
extern const char class0881b72c[] __asm__("s_09656910");
extern const char msgNotProc0881b72c[] __asm__("s_0965691c");
extern const char msgFmt0881ba48[] __asm__("s_09656b28");
extern const char nameA0881ba48[] __asm__("s_09656b40");
extern const char nameB0881ba48[] __asm__("s_09656b50");
extern const char file0881ba48[] __asm__("s_09656800");
extern const char msgIllegal0881ba48[] __asm__("s_096568dc");
extern const char class0881ba48[] __asm__("s_09656910");
extern const char msgNotProc0881ba48[] __asm__("s_0965691c");
extern const char msgFmt0881bb38[] __asm__("s_09656b28");
extern const char nameA0881bb38[] __asm__("s_09656b68");
extern const char nameB0881bb38[] __asm__("s_09656b78");
extern const char file0881bb38[] __asm__("s_09656800");
extern const char msgIllegal0881bb38[] __asm__("s_096568dc");
extern const char class0881bb38[] __asm__("s_09656910");
extern const char msgNotProc0881bb38[] __asm__("s_0965691c");
extern const char msgFmt0881bcb0[] __asm__("s_09656bdc");
extern const char nameA0881bcb0[] __asm__("s_09656c08");
extern const char nameB0881bcb0[] __asm__("s_09656c08");
extern const char file0881bcb0[] __asm__("s_09656800");
extern const char msgIllegal0881bcb0[] __asm__("s_096568dc");
extern const char class0881bcb0[] __asm__("s_09656910");
extern const char msgNotProc0881bcb0[] __asm__("s_0965691c");
extern const char msgFmt0881c2a0[] __asm__("s_09656bdc");
extern const char nameA0881c2a0[] __asm__("s_09656cec");
extern const char nameB0881c2a0[] __asm__("s_09656cec");
extern const char file0881c2a0[] __asm__("s_09656800");
extern const char msgIllegal0881c2a0[] __asm__("s_096568dc");
extern const char class0881c2a0[] __asm__("s_09656910");
extern const char msgNotProc0881c2a0[] __asm__("s_0965691c");
extern const char msgFmt0881c3c8[] __asm__("s_09656bdc");
extern const char nameA0881c3c8[] __asm__("s_09656d08");
extern const char nameB0881c3c8[] __asm__("s_09656d08");
extern const char file0881c3c8[] __asm__("s_09656800");
extern const char msgIllegal0881c3c8[] __asm__("s_096568dc");
extern const char class0881c3c8[] __asm__("s_09656910");
extern const char msgNotProc0881c3c8[] __asm__("s_0965691c");
extern const char msgFmt0881d6cc[] __asm__("s_09656bdc");
extern const char nameA0881d6cc[] __asm__("s_09656efc");
extern const char nameB0881d6cc[] __asm__("s_09656efc");
extern const char file0881d6cc[] __asm__("s_09656800");
extern const char msgIllegal0881d6cc[] __asm__("s_096568dc");
extern const char class0881d6cc[] __asm__("s_09656910");
extern const char msgNotProc0881d6cc[] __asm__("s_0965691c");
extern const char msgFmt0881d7b8[] __asm__("s_09656bdc");
extern const char nameA0881d7b8[] __asm__("s_09656f18");
extern const char nameB0881d7b8[] __asm__("s_09656f18");
extern const char file0881d7b8[] __asm__("s_09656800");
extern const char msgIllegal0881d7b8[] __asm__("s_096568dc");
extern const char class0881d7b8[] __asm__("s_09656910");
extern const char msgNotProc0881d7b8[] __asm__("s_0965691c");

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b060()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b060, nameA0881b060);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2969, file0881b060);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b060, class0881b060, nameB0881b060);
        hbErrorMsg(2972, file0881b060, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(21)) {
                transition(1, 21, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881b060, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b18c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b18c, nameA0881b18c);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2921, file0881b18c);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b18c, class0881b18c, nameB0881b18c);
        hbErrorMsg(2924, file0881b18c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(21)) {
                transition(1, 21, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881b18c, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b2b8()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b2b8, nameA0881b2b8);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2873, file0881b2b8);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b2b8, class0881b2b8, nameB0881b2b8);
        hbErrorMsg(2876, file0881b2b8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(21)) {
                transition(1, 21, 27);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881b2b8, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b3e4()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b3e4, nameA0881b3e4);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2825, file0881b3e4);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b3e4, class0881b3e4, nameB0881b3e4);
        hbErrorMsg(2828, file0881b3e4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                transition(1, 13, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881b3e4, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b510()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b510, nameA0881b510);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2777, file0881b510);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b510, class0881b510, nameB0881b510);
        hbErrorMsg(2780, file0881b510, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                transition(1, 13, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881b510, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b63c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b63c, nameA0881b63c);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2740, file0881b63c);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b63c, class0881b63c, nameB0881b63c);
        hbErrorMsg(2743, file0881b63c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(msgNotProc0881b63c, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881b72c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881b72c, nameA0881b72c);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2703, file0881b72c);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881b72c, class0881b72c, nameB0881b72c);
        hbErrorMsg(2706, file0881b72c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(msgNotProc0881b72c, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881ba48()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881ba48, nameA0881ba48);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2614, file0881ba48);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881ba48, class0881ba48, nameB0881ba48);
        hbErrorMsg(2617, file0881ba48, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(msgNotProc0881ba48, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881bb38()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881bb38, nameA0881bb38);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2577, file0881bb38);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881bb38, class0881bb38, nameB0881bb38);
        hbErrorMsg(2580, file0881bb38, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(msgNotProc0881bb38, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881bcb0()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881bcb0, nameA0881bcb0);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2481, file0881bcb0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881bcb0, class0881bcb0, nameB0881bcb0);
        hbErrorMsg(2484, file0881bcb0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(24)) {
                transition(21, 24, 23);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881bcb0, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881c2a0()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881c2a0, nameA0881c2a0);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1976, file0881c2a0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881c2a0, class0881c2a0, nameB0881c2a0);
        hbErrorMsg(1979, file0881c2a0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(17)) {
                transition(13, 17, 15);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881c2a0, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881c3c8()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881c3c8, nameA0881c3c8);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1928, file0881c3c8);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881c3c8, class0881c3c8, nameB0881c3c8);
        hbErrorMsg(1931, file0881c3c8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(16)) {
                transition(13, 16, 14);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0881c3c8, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881d6cc()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881d6cc, nameA0881d6cc);
    if (m_sub.m_state == 31) {
        hbAssertFailed(999, file0881d6cc);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881d6cc, class0881d6cc, nameB0881d6cc);
        hbErrorMsg(1002, file0881d6cc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(msgNotProc0881d6cc, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096570c8");
void FSMBase::trigger0881d7b8()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0881d7b8, nameA0881d7b8);
    if (m_sub.m_state == 31) {
        hbAssertFailed(962, file0881d7b8);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0881d7b8, class0881d7b8, nameB0881d7b8);
        hbErrorMsg(965, file0881d7b8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(msgNotProc0881d7b8, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
