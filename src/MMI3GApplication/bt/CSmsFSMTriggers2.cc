/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo traceTrigger __asm__("d_09d05fa4");

struct FSMSub {
    char m_0[52];
    int m_state;
    int m_inAction;
};

class FSMBase {
public:
    void trigger08974324() __asm__("FUN_08974324");
    void trigger08974450() __asm__("FUN_08974450");
    void trigger0897457c() __asm__("FUN_0897457c");
    void trigger08974820() __asm__("FUN_08974820");
    void trigger08974948() __asm__("FUN_08974948");
    void trigger08974a70() __asm__("FUN_08974a70");
    void trigger08974b98() __asm__("FUN_08974b98");
    void trigger08974cc0() __asm__("FUN_08974cc0");
    void trigger08974f5c() __asm__("FUN_08974f5c");
    int isInState(int s) __asm__("FUN_08973bd8");
    void transition(int p, int f, int t) __asm__("FUN_08974290");

private:
    char m_0[64];
    FSMSub m_sub;
};

extern const char msgFmt08974324[] __asm__("s_096f1fe4");
extern const char nameA08974324[] __asm__("s_096f2000");
extern const char nameB08974324[] __asm__("s_096f200c");
extern const char file08974324[] __asm__("s_096f1ecc");
extern const char msgIllegal08974324[] __asm__("s_096f1f2c");
extern const char class08974324[] __asm__("s_096f1f60");
extern const char msgNotProc08974324[] __asm__("s_096f1f70");
extern const char msgFmt08974450[] __asm__("s_096f1fe4");
extern const char nameA08974450[] __asm__("s_096f2024");
extern const char nameB08974450[] __asm__("s_096f2034");
extern const char file08974450[] __asm__("s_096f1ecc");
extern const char msgIllegal08974450[] __asm__("s_096f1f2c");
extern const char class08974450[] __asm__("s_096f1f60");
extern const char msgNotProc08974450[] __asm__("s_096f1f70");
extern const char msgFmt0897457c[] __asm__("s_096f1fe4");
extern const char nameA0897457c[] __asm__("s_096f204c");
extern const char nameB0897457c[] __asm__("s_096f205c");
extern const char file0897457c[] __asm__("s_096f1ecc");
extern const char msgIllegal0897457c[] __asm__("s_096f1f2c");
extern const char class0897457c[] __asm__("s_096f1f60");
extern const char msgNotProc0897457c[] __asm__("s_096f1f70");
extern const char msgFmt08974820[] __asm__("s_096f1f04");
extern const char nameA08974820[] __asm__("s_096f208c");
extern const char nameB08974820[] __asm__("s_096f208c");
extern const char file08974820[] __asm__("s_096f1ecc");
extern const char msgIllegal08974820[] __asm__("s_096f1f2c");
extern const char class08974820[] __asm__("s_096f1f60");
extern const char msgNotProc08974820[] __asm__("s_096f1f70");
extern const char msgFmt08974948[] __asm__("s_096f1f04");
extern const char nameA08974948[] __asm__("s_096f2098");
extern const char nameB08974948[] __asm__("s_096f2098");
extern const char file08974948[] __asm__("s_096f1ecc");
extern const char msgIllegal08974948[] __asm__("s_096f1f2c");
extern const char class08974948[] __asm__("s_096f1f60");
extern const char msgNotProc08974948[] __asm__("s_096f1f70");
extern const char msgFmt08974a70[] __asm__("s_096f1f04");
extern const char nameA08974a70[] __asm__("s_096f20a8");
extern const char nameB08974a70[] __asm__("s_096f20a8");
extern const char file08974a70[] __asm__("s_096f1ecc");
extern const char msgIllegal08974a70[] __asm__("s_096f1f2c");
extern const char class08974a70[] __asm__("s_096f1f60");
extern const char msgNotProc08974a70[] __asm__("s_096f1f70");
extern const char msgFmt08974b98[] __asm__("s_096f1f04");
extern const char nameA08974b98[] __asm__("s_096f20bc");
extern const char nameB08974b98[] __asm__("s_096f20bc");
extern const char file08974b98[] __asm__("s_096f1ecc");
extern const char msgIllegal08974b98[] __asm__("s_096f1f2c");
extern const char class08974b98[] __asm__("s_096f1f60");
extern const char msgNotProc08974b98[] __asm__("s_096f1f70");
extern const char msgFmt08974cc0[] __asm__("s_096f1f04");
extern const char nameA08974cc0[] __asm__("s_096f20d4");
extern const char nameB08974cc0[] __asm__("s_096f20d4");
extern const char file08974cc0[] __asm__("s_096f1ecc");
extern const char msgIllegal08974cc0[] __asm__("s_096f1f2c");
extern const char class08974cc0[] __asm__("s_096f1f60");
extern const char msgNotProc08974cc0[] __asm__("s_096f1f70");
extern const char msgFmt08974f5c[] __asm__("s_096f1f04");
extern const char nameA08974f5c[] __asm__("s_096f20f0");
extern const char nameB08974f5c[] __asm__("s_096f20f0");
extern const char file08974f5c[] __asm__("s_096f1ecc");
extern const char msgIllegal08974f5c[] __asm__("s_096f1f2c");
extern const char class08974f5c[] __asm__("s_096f1f60");
extern const char msgNotProc08974f5c[] __asm__("s_096f1f70");

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974324()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974324, nameA08974324);
    if (m_sub.m_state == 23) {
        hbAssertFailed(1492, file08974324);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974324, class08974324, nameB08974324);
        hbErrorMsg(1495, file08974324, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                transition(2, 4, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974324, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974450()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974450, nameA08974450);
    if (m_sub.m_state == 23) {
        hbAssertFailed(1444, file08974450);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974450, class08974450, nameB08974450);
        hbErrorMsg(1447, file08974450, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                transition(2, 5, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974450, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger0897457c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0897457c, nameA0897457c);
    if (m_sub.m_state == 23) {
        hbAssertFailed(1396, file0897457c);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal0897457c, class0897457c, nameB0897457c);
        hbErrorMsg(1399, file0897457c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                transition(2, 4, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0897457c, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974820()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974820, nameA08974820);
    if (m_sub.m_state == 23) {
        hbAssertFailed(872, file08974820);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974820, class08974820, nameB08974820);
        hbErrorMsg(875, file08974820, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                transition(0, 1, 17);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974820, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974948()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974948, nameA08974948);
    if (m_sub.m_state == 23) {
        hbAssertFailed(690, file08974948);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974948, class08974948, nameB08974948);
        hbErrorMsg(693, file08974948, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                transition(0, 1, 13);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974948, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974a70()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974a70, nameA08974a70);
    if (m_sub.m_state == 23) {
        hbAssertFailed(605, file08974a70);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974a70, class08974a70, nameB08974a70);
        hbErrorMsg(608, file08974a70, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                transition(2, 3, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974a70, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974b98()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974b98, nameA08974b98);
    if (m_sub.m_state == 23) {
        hbAssertFailed(557, file08974b98);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974b98, class08974b98, nameB08974b98);
        hbErrorMsg(560, file08974b98, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(7, 9, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974b98, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974cc0()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974cc0, nameA08974cc0);
    if (m_sub.m_state == 23) {
        hbAssertFailed(452, file08974cc0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974cc0, class08974cc0, nameB08974cc0);
        hbErrorMsg(455, file08974cc0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                transition(7, 11, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974cc0, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f235c");
void FSMBase::trigger08974f5c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08974f5c, nameA08974f5c);
    if (m_sub.m_state == 23) {
        hbAssertFailed(215, file08974f5c);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal08974f5c, class08974f5c, nameB08974f5c);
        hbErrorMsg(218, file08974f5c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(21)) {
                transition(0, 21, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08974f5c, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
