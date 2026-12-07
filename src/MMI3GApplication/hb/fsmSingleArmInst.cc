/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

struct FsmSub834 {
    char m_0[8];
    int m_state;
    int m_inAction;
};

struct FsmStub834 {
};

typedef void (*FsmStubFn834)(FsmStub834 *, const int &);

class Fsm834 {
public:
    int isInState(int s) __asm__("FUN_0834da80");
    char m_0[32];
    FsmStub834 *m_stub;
    char m_36[28];
    FsmSub834 m_sub;
};

extern const char file834[] __asm__("s_09490d08");
extern const char msgIllegal834[] __asm__("s_09490d84");
extern const char class834[] __asm__("s_09490db8");
extern const char msgNotProc834[] __asm__("s_09490df4");
extern const char msgAct834[] __asm__("s_09490dcc");
extern const char msgFmt834[] __asm__("s_09490e60");
extern const char *const stateNames834[] __asm__("d_094914a8");

extern const CHBTraceInfo trace0834df34 __asm__("d_09cd8e70");
extern const char name0834df34[] __asm__("s_09490e78");
extern const char sA0834df34[] __asm__("s_09490cac");
extern const char sB0834df34[] __asm__("s_09490c8c");

class T0834df34 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834df34");
};

void T0834df34::trigger()
{
    CHBTrace trace(&trace0834df34);
    trace.info(msgFmt834, name0834df34);
    if (m_sub.m_state == 8) {
        hbAssertFailed(2354, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834df34);
        hbErrorMsg(2357, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(msgAct834, sA0834df34, sA0834df34, sB0834df34);
                char *vt = *(char **)m_stub + 124;
                (*(FsmStubFn834 *)(vt + 16))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834e084 __asm__("d_09cd8e70");
extern const char name0834e084[] __asm__("s_09490e94");
extern const char sA0834e084[] __asm__("s_09490c8c");
extern const char sB0834e084[] __asm__("s_09490c70");

class T0834e084 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834e084");
};

void T0834e084::trigger()
{
    CHBTrace trace(&trace0834e084);
    trace.info(msgFmt834, name0834e084);
    if (m_sub.m_state == 8) {
        hbAssertFailed(2302, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834e084);
        hbErrorMsg(2305, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834e084, sA0834e084, sB0834e084);
                char *vt = *(char **)m_stub + 124;
                (*(FsmStubFn834 *)(vt + 12))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834e320 __asm__("d_09cd8e70");
extern const char name0834e320[] __asm__("s_09490ed0");
extern const char sA0834e320[] __asm__("s_09490c8c");
extern const char sB0834e320[] __asm__("s_09490c70");

class T0834e320 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834e320");
};

void T0834e320::trigger()
{
    CHBTrace trace(&trace0834e320);
    trace.info(msgFmt834, name0834e320);
    if (m_sub.m_state == 8) {
        hbAssertFailed(2150, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834e320);
        hbErrorMsg(2153, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834e320, sA0834e320, sB0834e320);
                char *vt = *(char **)m_stub + 124;
                (*(FsmStubFn834 *)(vt + 8))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834e470 __asm__("d_09cd8e70");
extern const char name0834e470[] __asm__("s_09490ef0");
extern const char sA0834e470[] __asm__("s_09490cac");
extern const char sB0834e470[] __asm__("s_09490c8c");

class T0834e470 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834e470");
};

void T0834e470::trigger()
{
    CHBTrace trace(&trace0834e470);
    trace.info(msgFmt834, name0834e470);
    if (m_sub.m_state == 8) {
        hbAssertFailed(2098, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834e470);
        hbErrorMsg(2101, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(msgAct834, sA0834e470, sA0834e470, sB0834e470);
                char *vt = *(char **)m_stub + 64;
                (*(FsmStubFn834 *)(vt + 24))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834e718 __asm__("d_09cd8e70");
extern const char name0834e718[] __asm__("s_09490f30");
extern const char sA0834e718[] __asm__("s_09490c8c");
extern const char sB0834e718[] __asm__("s_09490c70");

class T0834e718 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834e718");
};

void T0834e718::trigger()
{
    CHBTrace trace(&trace0834e718);
    trace.info(msgFmt834, name0834e718);
    if (m_sub.m_state == 8) {
        hbAssertFailed(1994, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834e718);
        hbErrorMsg(1997, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834e718, sA0834e718, sB0834e718);
                char *vt = *(char **)m_stub + 124;
                (*(FsmStubFn834 *)(vt + 4))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834e868 __asm__("d_09cd8e70");
extern const char name0834e868[] __asm__("s_09490f50");
extern const char sA0834e868[] __asm__("s_09490cac");
extern const char sB0834e868[] __asm__("s_09490c8c");

class T0834e868 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834e868");
};

void T0834e868::trigger()
{
    CHBTrace trace(&trace0834e868);
    trace.info(msgFmt834, name0834e868);
    if (m_sub.m_state == 8) {
        hbAssertFailed(1942, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834e868);
        hbErrorMsg(1945, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(msgAct834, sA0834e868, sA0834e868, sB0834e868);
                char *vt = *(char **)m_stub + 64;
                (*(FsmStubFn834 *)(vt + 56))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834e9b8 __asm__("d_09cd8e70");
extern const char name0834e9b8[] __asm__("s_09490f6c");
extern const char sA0834e9b8[] __asm__("s_09490c8c");
extern const char sB0834e9b8[] __asm__("s_09490c70");

class T0834e9b8 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834e9b8");
};

void T0834e9b8::trigger()
{
    CHBTrace trace(&trace0834e9b8);
    trace.info(msgFmt834, name0834e9b8);
    if (m_sub.m_state == 8) {
        hbAssertFailed(1890, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834e9b8);
        hbErrorMsg(1893, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834e9b8, sA0834e9b8, sB0834e9b8);
                char *vt = *(char **)m_stub + 64;
                (*(FsmStubFn834 *)(vt + 52))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834eb08 __asm__("d_09cd8e70");
extern const char name0834eb08[] __asm__("s_09490f80");
extern const char sA0834eb08[] __asm__("s_09490c8c");
extern const char sB0834eb08[] __asm__("s_09490c70");

class T0834eb08 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834eb08");
};

void T0834eb08::trigger()
{
    CHBTrace trace(&trace0834eb08);
    trace.info(msgFmt834, name0834eb08);
    if (m_sub.m_state == 8) {
        hbAssertFailed(1838, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834eb08);
        hbErrorMsg(1841, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834eb08, sA0834eb08, sB0834eb08);
                char *vt = *(char **)m_stub + 64;
                (*(FsmStubFn834 *)(vt + 48))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834ec58 __asm__("d_09cd8e70");
extern const char name0834ec58[] __asm__("s_09490f98");
extern const char sA0834ec58[] __asm__("s_09490c8c");
extern const char sB0834ec58[] __asm__("s_09490c70");

class T0834ec58 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834ec58");
};

void T0834ec58::trigger()
{
    CHBTrace trace(&trace0834ec58);
    trace.info(msgFmt834, name0834ec58);
    if (m_sub.m_state == 8) {
        hbAssertFailed(1786, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834ec58);
        hbErrorMsg(1789, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834ec58, sA0834ec58, sB0834ec58);
                char *vt = *(char **)m_stub + 64;
                (*(FsmStubFn834 *)(vt + 44))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834eda8 __asm__("d_09cd8e70");
extern const char name0834eda8[] __asm__("s_09490fb0");
extern const char sA0834eda8[] __asm__("s_09490c8c");
extern const char sB0834eda8[] __asm__("s_09490c70");

class T0834eda8 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834eda8");
};

void T0834eda8::trigger()
{
    CHBTrace trace(&trace0834eda8);
    trace.info(msgFmt834, name0834eda8);
    if (m_sub.m_state == 8) {
        hbAssertFailed(1734, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834eda8);
        hbErrorMsg(1737, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834eda8, sA0834eda8, sB0834eda8);
                char *vt = *(char **)m_stub + 64;
                (*(FsmStubFn834 *)(vt + 40))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0834f1d4 __asm__("d_09cd8e70");
extern const char name0834f1d4[] __asm__("s_09491008");
extern const char sA0834f1d4[] __asm__("s_09490c8c");
extern const char sB0834f1d4[] __asm__("s_09490c70");

class T0834f1d4 : public Fsm834 {
public:
    void trigger() __asm__("FUN_0834f1d4");
};

void T0834f1d4::trigger()
{
    CHBTrace trace(&trace0834f1d4);
    trace.info(msgFmt834, name0834f1d4);
    if (m_sub.m_state == 8) {
        hbAssertFailed(1562, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name0834f1d4);
        hbErrorMsg(1565, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(msgAct834, sA0834f1d4, sA0834f1d4, sB0834f1d4);
                char *vt = *(char **)m_stub + 64;
                (*(FsmStubFn834 *)(vt + 32))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

