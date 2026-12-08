/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

class FSMBAct {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void act5(int a);
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void act12(int a, int b);
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void act17(int a);
    virtual void s18();
    virtual void act19(int a);
    virtual void act20();
};

struct FSMBSub {
    char m_0[8];
    int m_8;
    char m_c[12];
    int m_18;
    char m_1c[52 - 28];
    int m_state;
    int m_inAction;
};

class FSM20D {
public:
    void trigger08973ec0(int a) __asm__("FUN_08973ec0");
    void trigger08974de8() __asm__("FUN_08974de8");
    void trigger08975828(int a) __asm__("FUN_08975828");
    void trigger08975990(int a) __asm__("FUN_08975990");
    void trigger08975ccc(int a, int b) __asm__("FUN_08975ccc");
    void trigger08975e3c(int a) __asm__("FUN_08975e3c");
    void trigger08975fa4() __asm__("FUN_08975fa4");
    void trigger089755dc() __asm__("FUN_089755dc");
    int isInState(int s) __asm__("FUN_08973bd8");
    void transition(int p, int f, int t) __asm__("FUN_08974290");
    void setX08973c14(int v) __asm__("FUN_08973c14");
    void setX089740e8(int v) __asm__("FUN_089740e8");

private:
    char m_0[16];
    FSMBAct *m_10;
    int m_14;
    char m_18[24];
    int m_30;
    char m_34[12];
    FSMBSub m_sub;
};

extern const CHBTraceInfo traceB __asm__("d_09d05fa4");
extern const char *const stateNamesB[] __asm__("d_096f235c");
extern const char msgFmtB[] __asm__("s_096f1f04");
extern const char fileB[] __asm__("s_096f1ecc");
extern const char msgIllegalB[] __asm__("s_096f1f2c");
extern const char classB[] __asm__("s_096f1f60");
extern const char msgNotProcB[] __asm__("s_096f1f70");

extern const char nameA08973ec0[] __asm__("s_096f1f8c");
extern const char msgActB[] __asm__("s_096f1fa8");
extern const char msgAct08973ec0[] __asm__("s_096f1fa8");
extern const char actA08973ec0[] __asm__("s_096f1dfc");
extern const char actB08973ec0[] __asm__("s_096f1db8");

void FSM20D::trigger08973ec0(int a)
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA08973ec0);
    if (m_sub.m_state == 23) {
        hbAssertFailed(400, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA08973ec0);
        hbErrorMsg(403, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(msgAct08973ec0, actA08973ec0, actA08973ec0, actB08973ec0);
                m_10->act5(a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA08974de8[] __asm__("s_096f20e8");

void FSM20D::trigger08974de8()
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA08974de8);
    if (m_sub.m_state == 23) {
        hbAssertFailed(263, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA08974de8);
        hbErrorMsg(266, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(0, 2, 12);
            } else if (isInState(13)) {
                transition(0, 13, 12);
            } else if (isInState(17)) {
                transition(0, 17, 12);
            } else if (isInState(7)) {
                transition(0, 7, 22);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char actA08975828[] __asm__("s_096f1e80");
extern const char actB08975828[] __asm__("s_096f1e90");
extern const char actC08975828[] __asm__("s_096f1e64");

extern const char nameA08975828[] __asm__("s_096f21e8");

void FSM20D::trigger08975828(int a)
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA08975828);
    if (m_sub.m_state == 23) {
        hbAssertFailed(977, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA08975828);
        hbErrorMsg(980, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(19)) {
                trace.info(msgActB, actA08975828, actB08975828, actC08975828);
                setX08973c14(19);
                m_10->act19(a);
                setX089740e8(20);
                m_sub.m_18 = 20;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char actA08975990[] __asm__("s_096f1e70");
extern const char actB08975990[] __asm__("s_096f1e80");
extern const char actC08975990[] __asm__("s_096f1e64");

extern const char nameA08975990[] __asm__("s_096f2208");

void FSM20D::trigger08975990(int a)
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA08975990);
    if (m_sub.m_state == 23) {
        hbAssertFailed(920, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA08975990);
        hbErrorMsg(923, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(18)) {
                trace.info(msgActB, actA08975990, actB08975990, actC08975990);
                setX08973c14(18);
                m_10->act17(a);
                setX089740e8(19);
                m_sub.m_18 = 19;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char actA08975ccc[] __asm__("s_096f1e34");
extern const char actB08975ccc[] __asm__("s_096f1e44");
extern const char actC08975ccc[] __asm__("s_096f1e24");

extern const char nameA08975ccc[] __asm__("s_096f226c");

void FSM20D::trigger08975ccc(int a, int b)
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA08975ccc);
    if (m_sub.m_state == 23) {
        hbAssertFailed(738, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA08975ccc);
        hbErrorMsg(741, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(14)) {
                trace.info(msgActB, actA08975ccc, actB08975ccc, actC08975ccc);
                setX08973c14(14);
                m_10->act12(a, b);
                setX089740e8(15);
                m_sub.m_8 = 15;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char actA08975e3c[] __asm__("s_096f1dc0");
extern const char actB08975e3c[] __asm__("s_096f1dfc");
extern const char actC08975e3c[] __asm__("s_096f1db8");

extern const char nameA08975e3c[] __asm__("s_096f228c");

void FSM20D::trigger08975e3c(int a)
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA08975e3c);
    if (m_sub.m_state == 23) {
        hbAssertFailed(500, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA08975e3c);
        hbErrorMsg(503, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(8)) {
                trace.info(msgActB, actA08975e3c, actB08975e3c, actC08975e3c);
                setX08973c14(8);
                m_10->act5(a);
                setX089740e8(11);
                m_30 = 11;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char actA08975fa4[] __asm__("s_096f1d50");
extern const char actB08975fa4[] __asm__("s_096f1d58");
extern const char actC08975fa4[] __asm__("s_096f1d40");

extern const char nameA08975fa4[] __asm__("s_096f22ac");

void FSM20D::trigger08975fa4()
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA08975fa4);
    if (m_sub.m_state == 23) {
        hbAssertFailed(344, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA08975fa4);
        hbErrorMsg(347, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(msgActB, actA08975fa4, actB08975fa4, actC08975fa4);
                setX08973c14(1);
                setX089740e8(2);
                m_14 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char nameA089755dc[] __asm__("s_096f21d8");
extern const char actA089755dc[] __asm__("s_096f1d58");
extern const char actB089755dc[] __asm__("s_096f1d50");
extern const char actC089755dc[] __asm__("s_096f1d40");
extern const char actD089755dc[] __asm__("s_096f1e24");
extern const char actE089755dc[] __asm__("s_096f1e64");
extern const char actF089755dc[] __asm__("s_096f1db8");
extern const char actG089755dc[] __asm__("s_096f1e9c");

void FSM20D::trigger089755dc()
{
    CHBTrace trace(&traceB);
    trace.info(msgFmtB, nameA089755dc);
    if (m_sub.m_state == 23) {
        hbAssertFailed(1034, fileB);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegalB, classB, nameA089755dc);
        hbErrorMsg(1037, fileB, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(msgActB, actA089755dc, actB089755dc, actC089755dc);
                setX08973c14(2);
                m_10->act20();
                setX089740e8(1);
                m_14 = 1;
            } else if (isInState(13)) {
                trace.info(msgActB, actD089755dc, actB089755dc, actC089755dc);
                setX08973c14(13);
                m_10->act20();
                setX089740e8(1);
                m_14 = 1;
            } else if (isInState(17)) {
                trace.info(msgActB, actE089755dc, actB089755dc, actC089755dc);
                setX08973c14(17);
                m_10->act20();
                setX089740e8(1);
                m_14 = 1;
            } else if (isInState(7)) {
                trace.info(msgActB, actF089755dc, actF089755dc, actC089755dc);
                m_10->act20();
            } else if (isInState(21)) {
                trace.info(msgActB, actG089755dc, actG089755dc, actC089755dc);
                m_10->act20();
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProcB, stateNamesB[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
