/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

class FSMEAct {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void act4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void act31(int a);
    virtual void act32(int a);
    virtual void s33();
    virtual void act34();
};

class FSM20E {
public:
    void trigger08976a20() __asm__("FUN_08976a20");
    void trigger08978b14() __asm__("FUN_08978b14");
    void trigger08978c58() __asm__("FUN_08978c58");
    void trigger089796d8() __asm__("FUN_089796d8");
    void trigger08979830(int a) __asm__("FUN_08979830");
    void trigger0897a100() __asm__("FUN_0897a100");
    void setX08976c64(int v) __asm__("FUN_08976c64");
    int isInState(int s) __asm__("FUN_089764d8");
    void transition(int p, int f, int t) __asm__("FUN_08977014");
    void setX08976534(int v) __asm__("FUN_08976534");
    void setX08976c9c(int v) __asm__("FUN_08976c9c");

private:
    char m_0[32];
    FSMEAct *m_20;
    char m_24[12];
    int m_30;
    int m_34;
    char m_38[0xd8 - 56];
    int m_d8;
    char m_dc[0xfc - 0xdc];
    int m_state;
    int m_inAction;
};

extern const CHBTraceInfo traceE __asm__("d_09d05fc0");
extern const char *const stateNamesE[] __asm__("d_096f2fec");
extern const char fileE[] __asm__("s_096f2930");
extern const char msgIllegalE[] __asm__("s_096f29a4");
extern const char classE[] __asm__("s_096f29d8");
extern const char msgNotProcE[] __asm__("s_096f29e8");

extern const char msgFmt08976a20[] __asm__("s_096f2a04");
extern const char nameA08976a20[] __asm__("s_096f2a1c");
extern const char nameB08976a20[] __asm__("s_096f2a30");
extern const char msgAct08976a20[] __asm__("s_096f2a4c");
extern const char actA08976a20[] __asm__("s_096f25c4");
extern const char actB08976a20[] __asm__("s_096f2570");

void FSM20E::trigger08976a20()
{
    CHBTrace trace(&traceE);
    trace.info(msgFmt08976a20, nameA08976a20);
    if (m_state == 53) {
        hbAssertFailed(1362, fileE);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalE, classE, nameB08976a20);
        hbErrorMsg(1365, fileE, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(8)) {
                trace.info(msgAct08976a20, actA08976a20, actA08976a20, actB08976a20);
                m_20->act34();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcE, stateNamesE[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char msgFmtD6c[] __asm__("s_096f2d6c");
extern const char nameA08978b14[] __asm__("s_096f2db8");

void FSM20E::trigger08978b14()
{
    CHBTrace trace(&traceE);
    trace.info(msgFmtD6c, nameA08978b14);
    if (m_state == 53) {
        hbAssertFailed(1026, fileE);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalE, classE, nameA08978b14);
        hbErrorMsg(1029, fileE, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(32)) {
                transition(28, 32, 33);
            } else if (isInState(25)) {
                transition(23, 25, 26);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcE, stateNamesE[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA08978c58[] __asm__("s_096f2dd4");

void FSM20E::trigger08978c58()
{
    CHBTrace trace(&traceE);
    trace.info(msgFmtD6c, nameA08978c58);
    if (m_state == 53) {
        hbAssertFailed(956, fileE);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalE, classE, nameA08978c58);
        hbErrorMsg(959, fileE, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(40)) {
                transition(39, 40, 44);
            } else if (isInState(44)) {
                transition(39, 44, 41);
            } else if (isInState(20)) {
                transition(19, 20, 21);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcE, stateNamesE[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA089796d8[] __asm__("s_096f2e80");
extern const char msgAct089796d8[] __asm__("s_096f2a4c");
extern const char actA089796d8[] __asm__("s_096f288c");
extern const char actB089796d8[] __asm__("s_096f289c");
extern const char actC089796d8[] __asm__("s_096f2880");

void FSM20E::trigger089796d8()
{
    CHBTrace trace(&traceE);
    trace.info(msgFmtD6c, nameA089796d8);
    if (m_state == 53) {
        hbAssertFailed(1258, fileE);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalE, classE, nameA089796d8);
        hbErrorMsg(1261, fileE, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(46)) {
                trace.info(msgAct089796d8, actA089796d8, actB089796d8, actC089796d8);
                setX08976534(46);
                setX08976c9c(47);
                m_d8 = 47;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcE, stateNamesE[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA08979830[] __asm__("s_096f2e94");
extern const char actA08979830[] __asm__("s_096f289c");
extern const char actB08979830[] __asm__("s_096f28ac");
extern const char actC08979830[] __asm__("s_096f2880");
extern const char actD08979830[] __asm__("s_096f2590");
extern const char actE08979830[] __asm__("s_096f25a4");
extern const char actF08979830[] __asm__("s_096f257c");

void FSM20E::trigger08979830(int a)
{
    CHBTrace trace(&traceE);
    trace.info(msgFmtD6c, nameA08979830);
    if (m_state == 53) {
        hbAssertFailed(1181, fileE);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalE, classE, nameA08979830);
        hbErrorMsg(1184, fileE, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(47)) {
                trace.info(msgAct089796d8, actA08979830, actB08979830, actC08979830);
                setX08976534(47);
                m_20->act32(a);
                setX08976c9c(48);
                m_d8 = 48;
            } else if (isInState(5)) {
                trace.info(msgAct089796d8, actD08979830, actE08979830, actF08979830);
                setX08976534(5);
                m_20->act31(a);
                setX08976c9c(6);
                m_34 = 6;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcE, stateNamesE[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA0897a100[] __asm__("s_096f2f5c");
extern const char actB0897a100[] __asm__("s_096f25b4");
extern const char actC0897a100[] __asm__("s_096f28c4");

void FSM20E::trigger0897a100()
{
    CHBTrace trace(&traceE);
    trace.info(msgFmtD6c, nameA0897a100);
    if (m_state == 53) {
        hbAssertFailed(396, fileE);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegalE, classE, nameA0897a100);
        hbErrorMsg(399, fileE, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(8)) {
                trace.info(msgAct089796d8, actA08976a20, actA08976a20, actB08976a20);
                m_20->act4();
                setX08976c64(7);
            } else if (isInState(7)) {
                trace.info(msgAct089796d8, actB0897a100, actC0897a100, actB08976a20);
                setX08976534(7);
                m_20->act4();
                setX08976c9c(49);
                m_30 = 49;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcE, stateNamesE[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}
