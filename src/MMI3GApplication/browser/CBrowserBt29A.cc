/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo traceTrigger __asm__("d_09cfc71c");
extern const char *const stateNames[] __asm__("d_096570c8");

struct FSMSub {
    char m_0[40];
    int m_state;
    int m_inAction;
};

typedef void (*VFn)(char *);
typedef void (*VFnA)(char *, int);

class FSMBase {
public:
    void trigger0881c7cc(int a) __asm__("FUN_0881c7cc");
    void trigger0881c950() __asm__("FUN_0881c950");
    void trigger0881cac4() __asm__("FUN_0881cac4");
    void trigger0881cc38(int a) __asm__("FUN_0881cc38");
    void trigger0881cdb4(int a) __asm__("FUN_0881cdb4");
    void trigger0881cf30() __asm__("FUN_0881cf30");
    void trigger0881d0a0() __asm__("FUN_0881d0a0");
    void trigger0881d210() __asm__("FUN_0881d210");
    void trigger0881d8a4(int a) __asm__("FUN_0881d8a4");
    void trigger0881da24() __asm__("FUN_0881da24");
    int isInState(int s) __asm__("FUN_0881a738");

private:
    char m_0[32];
    char *m_32;
    char m_36[124 - 36];
    FSMSub m_sub;
};

extern const char fmt0881c7cc[] __asm__("s_09656bdc");
extern const char nameA0881c7cc[] __asm__("s_09656dc4");
extern const char nameB0881c7cc[] __asm__("s_09656dc4");
extern const char file0881c7cc[] __asm__("s_09656800");
extern const char ifmt0881c7cc[] __asm__("s_096568dc");
extern const char cls0881c7cc[] __asm__("s_09656910");
extern const char notp0881c7cc[] __asm__("s_0965691c");
extern const char fm00881c7cc[] __asm__("s_09656860");
extern const char nm00881c7cc[] __asm__("s_0965658c");
extern const char stack00881c7cc[] __asm__("s_09656580");
extern const char fm10881c7cc[] __asm__("s_09656860");
extern const char nm10881c7cc[] __asm__("s_096565a0");
extern const char stack10881c7cc[] __asm__("s_09656570");

void FSMBase::trigger0881c7cc(int a)
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881c7cc, nameA0881c7cc);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1705, file0881c7cc);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881c7cc, cls0881c7cc, nameB0881c7cc);
        hbErrorMsg(1708, file0881c7cc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(fm00881c7cc, nm00881c7cc, nm00881c7cc, stack00881c7cc);
                (*(VFnA *)(*(char **)m_32 + 64 + 16))(m_32, a);
            } else if (isInState(4)) {
                trace.info(fm10881c7cc, nm10881c7cc, nm10881c7cc, stack10881c7cc);
                (*(VFnA *)(*(char **)m_32 + 64 + 16))(m_32, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881c7cc, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881c950[] __asm__("s_09656bdc");
extern const char nameA0881c950[] __asm__("s_09656de0");
extern const char nameB0881c950[] __asm__("s_09656de0");
extern const char file0881c950[] __asm__("s_09656800");
extern const char ifmt0881c950[] __asm__("s_096568dc");
extern const char cls0881c950[] __asm__("s_09656910");
extern const char notp0881c950[] __asm__("s_0965691c");
extern const char fm00881c950[] __asm__("s_09656860");
extern const char nm00881c950[] __asm__("s_096565a0");
extern const char stack00881c950[] __asm__("s_09656570");
extern const char fm10881c950[] __asm__("s_09656860");
extern const char nm10881c950[] __asm__("s_09656570");
extern const char stack10881c950[] __asm__("s_09656564");

void FSMBase::trigger0881c950()
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881c950, nameA0881c950);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1638, file0881c950);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881c950, cls0881c950, nameB0881c950);
        hbErrorMsg(1641, file0881c950, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881c950, nm00881c950, nm00881c950, stack00881c950);
                (*(VFn *)(*(char **)m_32 + 64 + 12))(m_32);
            } else if (isInState(1)) {
                trace.info(fm10881c950, nm10881c950, nm10881c950, stack10881c950);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881c950, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881cac4[] __asm__("s_09656bdc");
extern const char nameA0881cac4[] __asm__("s_09656df8");
extern const char nameB0881cac4[] __asm__("s_09656df8");
extern const char file0881cac4[] __asm__("s_09656800");
extern const char ifmt0881cac4[] __asm__("s_096568dc");
extern const char cls0881cac4[] __asm__("s_09656910");
extern const char notp0881cac4[] __asm__("s_0965691c");
extern const char fm00881cac4[] __asm__("s_09656860");
extern const char nm00881cac4[] __asm__("s_096565a0");
extern const char stack00881cac4[] __asm__("s_09656570");
extern const char fm10881cac4[] __asm__("s_09656860");
extern const char nm10881cac4[] __asm__("s_09656570");
extern const char stack10881cac4[] __asm__("s_09656564");

void FSMBase::trigger0881cac4()
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881cac4, nameA0881cac4);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1571, file0881cac4);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881cac4, cls0881cac4, nameB0881cac4);
        hbErrorMsg(1574, file0881cac4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881cac4, nm00881cac4, nm00881cac4, stack00881cac4);
                (*(VFn *)(*(char **)m_32 + 64 + 8))(m_32);
            } else if (isInState(1)) {
                trace.info(fm10881cac4, nm10881cac4, nm10881cac4, stack10881cac4);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881cac4, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881cc38[] __asm__("s_09656bdc");
extern const char nameA0881cc38[] __asm__("s_09656e0c");
extern const char nameB0881cc38[] __asm__("s_09656e0c");
extern const char file0881cc38[] __asm__("s_09656800");
extern const char ifmt0881cc38[] __asm__("s_096568dc");
extern const char cls0881cc38[] __asm__("s_09656910");
extern const char notp0881cc38[] __asm__("s_0965691c");
extern const char fm00881cc38[] __asm__("s_09656860");
extern const char nm00881cc38[] __asm__("s_096565a0");
extern const char stack00881cc38[] __asm__("s_09656570");
extern const char fm10881cc38[] __asm__("s_09656860");
extern const char nm10881cc38[] __asm__("s_09656570");
extern const char stack10881cc38[] __asm__("s_09656564");

void FSMBase::trigger0881cc38(int a)
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881cc38, nameA0881cc38);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1504, file0881cc38);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881cc38, cls0881cc38, nameB0881cc38);
        hbErrorMsg(1507, file0881cc38, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881cc38, nm00881cc38, nm00881cc38, stack00881cc38);
                (*(VFnA *)(*(char **)m_32 + 64 + 4))(m_32, a);
            } else if (isInState(1)) {
                trace.info(fm10881cc38, nm10881cc38, nm10881cc38, stack10881cc38);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881cc38, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881cdb4[] __asm__("s_09656bdc");
extern const char nameA0881cdb4[] __asm__("s_09656e30");
extern const char nameB0881cdb4[] __asm__("s_09656e30");
extern const char file0881cdb4[] __asm__("s_09656800");
extern const char ifmt0881cdb4[] __asm__("s_096568dc");
extern const char cls0881cdb4[] __asm__("s_09656910");
extern const char notp0881cdb4[] __asm__("s_0965691c");
extern const char fm00881cdb4[] __asm__("s_09656860");
extern const char nm00881cdb4[] __asm__("s_096565a0");
extern const char stack00881cdb4[] __asm__("s_09656570");
extern const char fm10881cdb4[] __asm__("s_09656860");
extern const char nm10881cdb4[] __asm__("s_09656570");
extern const char stack10881cdb4[] __asm__("s_09656564");

void FSMBase::trigger0881cdb4(int a)
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881cdb4, nameA0881cdb4);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1437, file0881cdb4);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881cdb4, cls0881cdb4, nameB0881cdb4);
        hbErrorMsg(1440, file0881cdb4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881cdb4, nm00881cdb4, nm00881cdb4, stack00881cdb4);
                (*(VFnA *)(*(char **)m_32 + 64 + 0))(m_32, a);
            } else if (isInState(1)) {
                trace.info(fm10881cdb4, nm10881cdb4, nm10881cdb4, stack10881cdb4);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881cdb4, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881cf30[] __asm__("s_09656bdc");
extern const char nameA0881cf30[] __asm__("s_09656e58");
extern const char nameB0881cf30[] __asm__("s_09656e58");
extern const char file0881cf30[] __asm__("s_09656800");
extern const char ifmt0881cf30[] __asm__("s_096568dc");
extern const char cls0881cf30[] __asm__("s_09656910");
extern const char notp0881cf30[] __asm__("s_0965691c");
extern const char fm00881cf30[] __asm__("s_09656860");
extern const char nm00881cf30[] __asm__("s_096565a0");
extern const char stack00881cf30[] __asm__("s_09656570");
extern const char fm10881cf30[] __asm__("s_09656860");
extern const char nm10881cf30[] __asm__("s_09656570");
extern const char stack10881cf30[] __asm__("s_09656564");

void FSMBase::trigger0881cf30()
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881cf30, nameA0881cf30);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1370, file0881cf30);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881cf30, cls0881cf30, nameB0881cf30);
        hbErrorMsg(1373, file0881cf30, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881cf30, nm00881cf30, nm00881cf30, stack00881cf30);
                (*(VFn *)(*(char **)m_32 + 60))(m_32);
            } else if (isInState(1)) {
                trace.info(fm10881cf30, nm10881cf30, nm10881cf30, stack10881cf30);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881cf30, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881d0a0[] __asm__("s_09656bdc");
extern const char nameA0881d0a0[] __asm__("s_09656e70");
extern const char nameB0881d0a0[] __asm__("s_09656e70");
extern const char file0881d0a0[] __asm__("s_09656800");
extern const char ifmt0881d0a0[] __asm__("s_096568dc");
extern const char cls0881d0a0[] __asm__("s_09656910");
extern const char notp0881d0a0[] __asm__("s_0965691c");
extern const char fm00881d0a0[] __asm__("s_09656860");
extern const char nm00881d0a0[] __asm__("s_096565a0");
extern const char stack00881d0a0[] __asm__("s_09656570");
extern const char fm10881d0a0[] __asm__("s_09656860");
extern const char nm10881d0a0[] __asm__("s_09656570");
extern const char stack10881d0a0[] __asm__("s_09656564");

void FSMBase::trigger0881d0a0()
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881d0a0, nameA0881d0a0);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1303, file0881d0a0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881d0a0, cls0881d0a0, nameB0881d0a0);
        hbErrorMsg(1306, file0881d0a0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881d0a0, nm00881d0a0, nm00881d0a0, stack00881d0a0);
                (*(VFn *)(*(char **)m_32 + 52))(m_32);
            } else if (isInState(1)) {
                trace.info(fm10881d0a0, nm10881d0a0, nm10881d0a0, stack10881d0a0);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881d0a0, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881d210[] __asm__("s_09656bdc");
extern const char nameA0881d210[] __asm__("s_09656e88");
extern const char nameB0881d210[] __asm__("s_09656e88");
extern const char file0881d210[] __asm__("s_09656800");
extern const char ifmt0881d210[] __asm__("s_096568dc");
extern const char cls0881d210[] __asm__("s_09656910");
extern const char notp0881d210[] __asm__("s_0965691c");
extern const char fm00881d210[] __asm__("s_09656860");
extern const char nm00881d210[] __asm__("s_096565a0");
extern const char stack00881d210[] __asm__("s_09656570");
extern const char fm10881d210[] __asm__("s_09656860");
extern const char nm10881d210[] __asm__("s_09656570");
extern const char stack10881d210[] __asm__("s_09656564");

void FSMBase::trigger0881d210()
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881d210, nameA0881d210);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1236, file0881d210);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881d210, cls0881d210, nameB0881d210);
        hbErrorMsg(1239, file0881d210, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881d210, nm00881d210, nm00881d210, stack00881d210);
                (*(VFn *)(*(char **)m_32 + 56))(m_32);
            } else if (isInState(1)) {
                trace.info(fm10881d210, nm10881d210, nm10881d210, stack10881d210);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881d210, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881d8a4[] __asm__("s_09656bdc");
extern const char nameA0881d8a4[] __asm__("s_09656f4c");
extern const char nameB0881d8a4[] __asm__("s_09656f4c");
extern const char file0881d8a4[] __asm__("s_09656800");
extern const char ifmt0881d8a4[] __asm__("s_096568dc");
extern const char cls0881d8a4[] __asm__("s_09656910");
extern const char notp0881d8a4[] __asm__("s_0965691c");
extern const char fm00881d8a4[] __asm__("s_09656860");
extern const char nm00881d8a4[] __asm__("s_096565ac");
extern const char stack00881d8a4[] __asm__("s_096565a0");
extern const char fm10881d8a4[] __asm__("s_09656860");
extern const char nm10881d8a4[] __asm__("s_09656570");
extern const char stack10881d8a4[] __asm__("s_09656564");

void FSMBase::trigger0881d8a4(int a)
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881d8a4, nameA0881d8a4);
    if (m_sub.m_state == 31) {
        hbAssertFailed(858, file0881d8a4);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881d8a4, cls0881d8a4, nameB0881d8a4);
        hbErrorMsg(861, file0881d8a4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(fm00881d8a4, nm00881d8a4, nm00881d8a4, stack00881d8a4);
                (*(VFnA *)(*(char **)m_32 + 64 + 28))(m_32, a);
            } else if (isInState(1)) {
                trace.info(fm10881d8a4, nm10881d8a4, nm10881d8a4, stack10881d8a4);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881d8a4, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char fmt0881da24[] __asm__("s_09656bdc");
extern const char nameA0881da24[] __asm__("s_09656f68");
extern const char nameB0881da24[] __asm__("s_09656f68");
extern const char file0881da24[] __asm__("s_09656800");
extern const char ifmt0881da24[] __asm__("s_096568dc");
extern const char cls0881da24[] __asm__("s_09656910");
extern const char notp0881da24[] __asm__("s_0965691c");
extern const char fm00881da24[] __asm__("s_09656860");
extern const char nm00881da24[] __asm__("s_096565a0");
extern const char stack00881da24[] __asm__("s_09656570");
extern const char fm10881da24[] __asm__("s_09656860");
extern const char nm10881da24[] __asm__("s_09656570");
extern const char stack10881da24[] __asm__("s_09656564");

void FSMBase::trigger0881da24()
{
    CHBTrace trace(&traceTrigger);
    trace.info(fmt0881da24, nameA0881da24);
    if (m_sub.m_state == 31) {
        hbAssertFailed(791, file0881da24);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(ifmt0881da24, cls0881da24, nameB0881da24);
        hbErrorMsg(794, file0881da24, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(fm00881da24, nm00881da24, nm00881da24, stack00881da24);
                (*(VFn *)(*(char **)m_32 + 32))(m_32);
            } else if (isInState(1)) {
                trace.info(fm10881da24, nm10881da24, nm10881da24, stack10881da24);
                (*(VFn *)(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(notp0881da24, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

