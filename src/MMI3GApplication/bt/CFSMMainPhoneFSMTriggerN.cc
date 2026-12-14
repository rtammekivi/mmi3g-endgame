/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace0841fa70 __asm__("d_09cdb51c");
extern const char name0841fa70[] __asm__("s_0950d2c0");
extern const char file0841fa70[] __asm__("s_0950c9d0");
extern const char msgIllegal0841fa70[] __asm__("s_0950ca7c");
extern const char class0841fa70[] __asm__("s_0950cab0");
extern const char msgNotProc0841fa70[] __asm__("s_0950cac4");
extern const char msgFmt0841fa70[] __asm__("s_0950ca54");
extern const char *const stateNames0841fa70[] __asm__("d_0950d61c");
extern const char msgAct0841fa70[] __asm__("s_0950ca2c");
extern const char s0a0841fa70[] __asm__("s_0950c874");
extern const char s0b0841fa70[] __asm__("s_0950c884");
extern const char s0c0841fa70[] __asm__("s_0950c884");

struct Sub0841fa70 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0841fa70 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[56];
    Sub0841fa70 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger(int a) __asm__("FUN_0841fa70");
};

void T0841fa70::trigger(int a)
{
    CHBTrace trace(&trace0841fa70);
    trace.info(msgFmt0841fa70, name0841fa70);
    if (m_sub.m_state == 16) {
        hbAssertFailed(2051, file0841fa70);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0841fa70, class0841fa70, name0841fa70);
        hbErrorMsg(2054, file0841fa70, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(msgAct0841fa70, s0b0841fa70, s0c0841fa70, s0a0841fa70);
                (*(void (**)(char *, int))(*(char **)m_owner + 120))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0841fa70, stateNames0841fa70[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0841fbbc __asm__("d_09cdb51c");
extern const char name0841fbbc[] __asm__("s_0950d2ec");
extern const char file0841fbbc[] __asm__("s_0950c9d0");
extern const char msgIllegal0841fbbc[] __asm__("s_0950ca7c");
extern const char class0841fbbc[] __asm__("s_0950cab0");
extern const char msgNotProc0841fbbc[] __asm__("s_0950cac4");
extern const char msgFmt0841fbbc[] __asm__("s_0950ca54");
extern const char *const stateNames0841fbbc[] __asm__("d_0950d61c");
extern const char msgAct0841fbbc[] __asm__("s_0950ca2c");
extern const char s0a0841fbbc[] __asm__("s_0950c8f0");
extern const char s0b0841fbbc[] __asm__("s_0950c918");
extern const char s0c0841fbbc[] __asm__("s_0950c918");
extern const char s1a0841fbbc[] __asm__("s_0950c874");
extern const char s1b0841fbbc[] __asm__("s_0950c884");
extern const char s1c0841fbbc[] __asm__("s_0950c884");

struct Sub0841fbbc {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0841fbbc {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[56];
    Sub0841fbbc m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_0841fbbc");
};

void T0841fbbc::trigger()
{
    CHBTrace trace(&trace0841fbbc);
    trace.info(msgFmt0841fbbc, name0841fbbc);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1984, file0841fbbc);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0841fbbc, class0841fbbc, name0841fbbc);
        hbErrorMsg(1987, file0841fbbc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(msgAct0841fbbc, s0b0841fbbc, s0c0841fbbc, s0a0841fbbc);
                (*(void (**)(char *))(*(char **)m_owner + 112))(m_owner);
            } else if (check(1)) {
                trace.info(msgAct0841fbbc, s1b0841fbbc, s1c0841fbbc, s1a0841fbbc);
                (*(void (**)(char *))(*(char **)m_owner + 116))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0841fbbc, stateNames0841fbbc[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0841fd34 __asm__("d_09cdb51c");
extern const char name0841fd34[] __asm__("s_0950d304");
extern const char file0841fd34[] __asm__("s_0950c9d0");
extern const char msgIllegal0841fd34[] __asm__("s_0950ca7c");
extern const char class0841fd34[] __asm__("s_0950cab0");
extern const char msgNotProc0841fd34[] __asm__("s_0950cac4");
extern const char msgFmt0841fd34[] __asm__("s_0950ca54");
extern const char *const stateNames0841fd34[] __asm__("d_0950d61c");
extern const char msgAct0841fd34[] __asm__("s_0950ca2c");
extern const char s0a0841fd34[] __asm__("s_0950c8f0");
extern const char s0b0841fd34[] __asm__("s_0950c978");
extern const char s0c0841fd34[] __asm__("s_0950c978");
extern const char s1a0841fd34[] __asm__("s_0950c8f0");
extern const char s1b0841fd34[] __asm__("s_0950c900");
extern const char s1c0841fd34[] __asm__("s_0950c900");
extern const char s2a0841fd34[] __asm__("s_0950c874");
extern const char s2b0841fd34[] __asm__("s_0950c884");
extern const char s2c0841fd34[] __asm__("s_0950c884");

struct Sub0841fd34 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0841fd34 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[56];
    Sub0841fd34 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_0841fd34");
};

void T0841fd34::trigger()
{
    CHBTrace trace(&trace0841fd34);
    trace.info(msgFmt0841fd34, name0841fd34);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1902, file0841fd34);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0841fd34, class0841fd34, name0841fd34);
        hbErrorMsg(1905, file0841fd34, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(13)) {
                trace.info(msgAct0841fd34, s0b0841fd34, s0c0841fd34, s0a0841fd34);
                (*(void (**)(char *))(*(char **)m_owner + 108))(m_owner);
            } else if (check(7)) {
                trace.info(msgAct0841fd34, s1b0841fd34, s1c0841fd34, s1a0841fd34);
                (*(void (**)(char *))(*(char **)m_owner + 108))(m_owner);
            } else if (check(1)) {
                trace.info(msgAct0841fd34, s2b0841fd34, s2c0841fd34, s2a0841fd34);
                (*(void (**)(char *))(*(char **)m_owner + 116))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0841fd34, stateNames0841fd34[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0841fedc __asm__("d_09cdb51c");
extern const char name0841fedc[] __asm__("s_0950d31c");
extern const char file0841fedc[] __asm__("s_0950c9d0");
extern const char msgIllegal0841fedc[] __asm__("s_0950ca7c");
extern const char class0841fedc[] __asm__("s_0950cab0");
extern const char msgNotProc0841fedc[] __asm__("s_0950cac4");
extern const char msgFmt0841fedc[] __asm__("s_0950ca54");
extern const char *const stateNames0841fedc[] __asm__("d_0950d61c");
extern const char msgAct0841fedc[] __asm__("s_0950ca2c");
extern const char s0a0841fedc[] __asm__("s_0950c874");
extern const char s0b0841fedc[] __asm__("s_0950c884");
extern const char s0c0841fedc[] __asm__("s_0950c884");

struct Sub0841fedc {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0841fedc {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[56];
    Sub0841fedc m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger(int a) __asm__("FUN_0841fedc");
};

void T0841fedc::trigger(int a)
{
    CHBTrace trace(&trace0841fedc);
    trace.info(msgFmt0841fedc, name0841fedc);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1850, file0841fedc);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0841fedc, class0841fedc, name0841fedc);
        hbErrorMsg(1853, file0841fedc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(msgAct0841fedc, s0b0841fedc, s0c0841fedc, s0a0841fedc);
                (*(void (**)(char *, int))(*(char **)m_owner + 104))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0841fedc, stateNames0841fedc[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0842086c __asm__("d_09cdb51c");
extern const char name0842086c[] __asm__("s_0950d3f4");
extern const char file0842086c[] __asm__("s_0950c9d0");
extern const char msgIllegal0842086c[] __asm__("s_0950ca7c");
extern const char class0842086c[] __asm__("s_0950cab0");
extern const char msgNotProc0842086c[] __asm__("s_0950cac4");
extern const char msgFmt0842086c[] __asm__("s_0950ca54");
extern const char *const stateNames0842086c[] __asm__("d_0950d61c");
extern const char msgAct0842086c[] __asm__("s_0950ca2c");
extern const char s0a0842086c[] __asm__("s_0950c8f0");
extern const char s0b0842086c[] __asm__("s_0950c918");
extern const char s0c0842086c[] __asm__("s_0950c918");

struct Sub0842086c {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0842086c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[56];
    Sub0842086c m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_0842086c");
};

void T0842086c::trigger()
{
    CHBTrace trace(&trace0842086c);
    trace.info(msgFmt0842086c, name0842086c);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1299, file0842086c);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0842086c, class0842086c, name0842086c);
        hbErrorMsg(1302, file0842086c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(msgAct0842086c, s0b0842086c, s0c0842086c, s0a0842086c);
                (*(void (**)(char *))(*(char **)m_owner + 72))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0842086c, stateNames0842086c[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08421bd0 __asm__("d_09cdb51c");
extern const char name08421bd0[] __asm__("s_0950d554");
extern const char file08421bd0[] __asm__("s_0950c9d0");
extern const char msgIllegal08421bd0[] __asm__("s_0950ca7c");
extern const char class08421bd0[] __asm__("s_0950cab0");
extern const char msgNotProc08421bd0[] __asm__("s_0950cac4");
extern const char msgFmt08421bd0[] __asm__("s_0950ca54");
extern const char *const stateNames08421bd0[] __asm__("d_0950d61c");
extern const char msgAct08421bd0[] __asm__("s_0950ca2c");
extern const char s0a08421bd0[] __asm__("s_0950c874");
extern const char s0b08421bd0[] __asm__("s_0950c884");
extern const char s0c08421bd0[] __asm__("s_0950c884");

struct Sub08421bd0 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08421bd0 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[56];
    Sub08421bd0 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger(int a) __asm__("FUN_08421bd0");
};

void T08421bd0::trigger(int a)
{
    CHBTrace trace(&trace08421bd0);
    trace.info(msgFmt08421bd0, name08421bd0);
    if (m_sub.m_state == 16) {
        hbAssertFailed(229, file08421bd0);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08421bd0, class08421bd0, name08421bd0);
        hbErrorMsg(232, file08421bd0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(msgAct08421bd0, s0b08421bd0, s0c08421bd0, s0a08421bd0);
                (*(void (**)(char *, int))(*(char **)m_owner + 12))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08421bd0, stateNames08421bd0[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

