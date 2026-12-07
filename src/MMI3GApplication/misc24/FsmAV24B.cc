/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace08420028 __asm__("d_09cdb51c");
extern const char name08420028[] __asm__("s_0950d358");
extern const char file08420028[] __asm__("s_0950c9d0");
extern const char msgIllegal08420028[] __asm__("s_0950ca7c");
extern const char class08420028[] __asm__("s_0950cab0");
extern const char msgNotProc08420028[] __asm__("s_0950cac4");
extern const char msgFmt08420028[] __asm__("s_0950ca54");
extern const char *const stateNames08420028[] __asm__("d_0950d61c");
extern const char msgAct08420028[] __asm__("s_0950ca2c");
extern const char s0a08420028[] __asm__("s_0950c874");
extern const char s0b08420028[] __asm__("s_0950c884");
extern const char s0c08420028[] __asm__("s_0950c884");

struct Sub08420028 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08420028 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[56];
    Sub08420028 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger(int a) __asm__("FUN_08420028");
};

void T08420028::trigger(int a)
{
    CHBTrace trace(&trace08420028);
    trace.info(msgFmt08420028, name08420028);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1746, file08420028);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08420028, class08420028, name08420028);
        hbErrorMsg(1749, file08420028, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(msgAct08420028, s0b08420028, s0c08420028, s0a08420028);
                (*(void (**)(char *, int))(*(char **)m_owner + 96))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08420028, stateNames08420028[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08420174 __asm__("d_09cdb51c");
extern const char name08420174[] __asm__("s_0950d39c");
extern const char file08420174[] __asm__("s_0950c9d0");
extern const char msgIllegal08420174[] __asm__("s_0950ca7c");
extern const char class08420174[] __asm__("s_0950cab0");
extern const char msgNotProc08420174[] __asm__("s_0950cac4");
extern const char msgFmt08420174[] __asm__("s_0950ca54");
extern const char *const stateNames08420174[] __asm__("d_0950d61c");
extern const char msgAct08420174[] __asm__("s_0950ca2c");
extern const char s0a08420174[] __asm__("s_0950c918");
extern const char s0b08420174[] __asm__("s_0950c93c");
extern const char s0c08420174[] __asm__("s_0950c924");
extern const char s1a08420174[] __asm__("s_0950c918");
extern const char s1b08420174[] __asm__("s_0950c960");
extern const char s1c08420174[] __asm__("s_0950c924");
extern const char s2a08420174[] __asm__("s_0950c918");
extern const char s2b08420174[] __asm__("s_0950c924");
extern const char s2c08420174[] __asm__("s_0950c924");

struct Sub08420174 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08420174 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[32];
    int m_st;
    char m_p44[20];
    Sub08420174 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08420174");
};

void T08420174::trigger()
{
    CHBTrace trace(&trace08420174);
    trace.info(msgFmt08420174, name08420174);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1602, file08420174);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08420174, class08420174, name08420174);
        hbErrorMsg(1605, file08420174, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(10)) {
                trace.info(msgAct08420174, s0b08420174, s0c08420174, s0a08420174);
                leave(10);
                (*(void (**)(char *))(*(char **)m_owner + 88))(m_owner);
                enter(9);
                m_st = 9;
            } else if (check(12)) {
                trace.info(msgAct08420174, s1b08420174, s1c08420174, s1a08420174);
                leave(12);
                (*(void (**)(char *))(*(char **)m_owner + 88))(m_owner);
                enter(9);
                m_st = 9;
            } else if (check(9)) {
                trace.info(msgAct08420174, s2b08420174, s2c08420174, s2a08420174);
                (*(void (**)(char *))(*(char **)m_owner + 88))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08420174, stateNames08420174[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08420348 __asm__("d_09cdb51c");
extern const char name08420348[] __asm__("s_0950d3b4");
extern const char file08420348[] __asm__("s_0950c9d0");
extern const char msgIllegal08420348[] __asm__("s_0950ca7c");
extern const char class08420348[] __asm__("s_0950cab0");
extern const char msgNotProc08420348[] __asm__("s_0950cac4");
extern const char msgFmt08420348[] __asm__("s_0950ca54");
extern const char *const stateNames08420348[] __asm__("d_0950d61c");
extern const char msgAct08420348[] __asm__("s_0950ca2c");
extern const char s0a08420348[] __asm__("s_0950c918");
extern const char s0b08420348[] __asm__("s_0950c924");
extern const char s0c08420348[] __asm__("s_0950c93c");
extern const char s1a08420348[] __asm__("s_0950c918");
extern const char s1b08420348[] __asm__("s_0950c960");
extern const char s1c08420348[] __asm__("s_0950c93c");
extern const char s2a08420348[] __asm__("s_0950c918");
extern const char s2b08420348[] __asm__("s_0950c93c");
extern const char s2c08420348[] __asm__("s_0950c93c");

struct Sub08420348 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08420348 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[32];
    int m_st;
    char m_p44[20];
    Sub08420348 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08420348");
};

void T08420348::trigger()
{
    CHBTrace trace(&trace08420348);
    trace.info(msgFmt08420348, name08420348);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1510, file08420348);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08420348, class08420348, name08420348);
        hbErrorMsg(1513, file08420348, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(9)) {
                trace.info(msgAct08420348, s0b08420348, s0c08420348, s0a08420348);
                leave(9);
                (*(void (**)(char *))(*(char **)m_owner + 84))(m_owner);
                enter(10);
                m_st = 10;
            } else if (check(12)) {
                trace.info(msgAct08420348, s1b08420348, s1c08420348, s1a08420348);
                leave(12);
                (*(void (**)(char *))(*(char **)m_owner + 84))(m_owner);
                enter(10);
                m_st = 10;
            } else if (check(10)) {
                trace.info(msgAct08420348, s2b08420348, s2c08420348, s2a08420348);
                (*(void (**)(char *))(*(char **)m_owner + 84))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08420348, stateNames08420348[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0842051c __asm__("d_09cdb51c");
extern const char name0842051c[] __asm__("s_0950d3c8");
extern const char file0842051c[] __asm__("s_0950c9d0");
extern const char msgIllegal0842051c[] __asm__("s_0950ca7c");
extern const char class0842051c[] __asm__("s_0950cab0");
extern const char msgNotProc0842051c[] __asm__("s_0950cac4");
extern const char msgFmt0842051c[] __asm__("s_0950ca54");
extern const char *const stateNames0842051c[] __asm__("d_0950d61c");
extern const char msgAct0842051c[] __asm__("s_0950ca2c");
extern const char s0a0842051c[] __asm__("s_0950c918");
extern const char s0b0842051c[] __asm__("s_0950c93c");
extern const char s0c0842051c[] __asm__("s_0950c960");
extern const char s1a0842051c[] __asm__("s_0950c918");
extern const char s1b0842051c[] __asm__("s_0950c924");
extern const char s1c0842051c[] __asm__("s_0950c960");
extern const char s2a0842051c[] __asm__("s_0950c918");
extern const char s2b0842051c[] __asm__("s_0950c960");
extern const char s2c0842051c[] __asm__("s_0950c960");

struct Sub0842051c {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0842051c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[32];
    int m_st;
    char m_p44[20];
    Sub0842051c m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_0842051c");
};

void T0842051c::trigger()
{
    CHBTrace trace(&trace0842051c);
    trace.info(msgFmt0842051c, name0842051c);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1418, file0842051c);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0842051c, class0842051c, name0842051c);
        hbErrorMsg(1421, file0842051c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(10)) {
                trace.info(msgAct0842051c, s0b0842051c, s0c0842051c, s0a0842051c);
                leave(10);
                (*(void (**)(char *))(*(char **)m_owner + 80))(m_owner);
                enter(12);
                m_st = 12;
            } else if (check(9)) {
                trace.info(msgAct0842051c, s1b0842051c, s1c0842051c, s1a0842051c);
                leave(9);
                (*(void (**)(char *))(*(char **)m_owner + 80))(m_owner);
                enter(12);
                m_st = 12;
            } else if (check(12)) {
                trace.info(msgAct0842051c, s2b0842051c, s2c0842051c, s2a0842051c);
                (*(void (**)(char *))(*(char **)m_owner + 80))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0842051c, stateNames0842051c[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08421124 __asm__("d_09cdb51c");
extern const char name08421124[] __asm__("s_0950d4b0");
extern const char file08421124[] __asm__("s_0950c9d0");
extern const char msgIllegal08421124[] __asm__("s_0950ca7c");
extern const char class08421124[] __asm__("s_0950cab0");
extern const char msgNotProc08421124[] __asm__("s_0950cac4");
extern const char msgFmt08421124[] __asm__("s_0950ca54");
extern const char *const stateNames08421124[] __asm__("d_0950d61c");
extern const char msgAct08421124[] __asm__("s_0950ca2c");
extern const char s0a08421124[] __asm__("s_0950c8bc");
extern const char s0b08421124[] __asm__("s_0950c8d8");
extern const char s0c08421124[] __asm__("s_0950c8f0");
extern const char s1a08421124[] __asm__("s_0950c8bc");
extern const char s1b08421124[] __asm__("s_0950c984");
extern const char s1c08421124[] __asm__("s_0950c8f0");
extern const char s2a08421124[] __asm__("s_0950c8bc");
extern const char s2b08421124[] __asm__("s_0950c998");
extern const char s2c08421124[] __asm__("s_0950c8f0");

struct Sub08421124 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08421124 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[16];
    int m_st;
    char m_p28[36];
    Sub08421124 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08421124");
};

void T08421124::trigger()
{
    CHBTrace trace(&trace08421124);
    trace.info(msgFmt08421124, name08421124);
    if (m_sub.m_state == 16) {
        hbAssertFailed(673, file08421124);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08421124, class08421124, name08421124);
        hbErrorMsg(676, file08421124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(5)) {
                trace.info(msgAct08421124, s0b08421124, s0c08421124, s0a08421124);
                leave(5);
                (*(void (**)(char *))(*(char **)m_owner + 40))(m_owner);
                enter(6);
                m_st = 6;
            } else if (check(14)) {
                trace.info(msgAct08421124, s1b08421124, s1c08421124, s1a08421124);
                leave(14);
                (*(void (**)(char *))(*(char **)m_owner + 40))(m_owner);
                enter(6);
                m_st = 6;
            } else if (check(15)) {
                trace.info(msgAct08421124, s2b08421124, s2c08421124, s2a08421124);
                leave(15);
                (*(void (**)(char *))(*(char **)m_owner + 40))(m_owner);
                enter(6);
                m_st = 6;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08421124, stateNames08421124[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08421308 __asm__("d_09cdb51c");
extern const char name08421308[] __asm__("s_0950d4c8");
extern const char file08421308[] __asm__("s_0950c9d0");
extern const char msgIllegal08421308[] __asm__("s_0950ca7c");
extern const char class08421308[] __asm__("s_0950cab0");
extern const char msgNotProc08421308[] __asm__("s_0950cac4");
extern const char msgFmt08421308[] __asm__("s_0950ca54");
extern const char *const stateNames08421308[] __asm__("d_0950d61c");
extern const char msgAct08421308[] __asm__("s_0950ca2c");
extern const char s0a08421308[] __asm__("s_0950c8bc");
extern const char s0b08421308[] __asm__("s_0950c8d8");
extern const char s0c08421308[] __asm__("s_0950c984");
extern const char s1a08421308[] __asm__("s_0950c8bc");
extern const char s1b08421308[] __asm__("s_0950c8f0");
extern const char s1c08421308[] __asm__("s_0950c984");
extern const char s2a08421308[] __asm__("s_0950c8bc");
extern const char s2b08421308[] __asm__("s_0950c998");
extern const char s2c08421308[] __asm__("s_0950c984");

struct Sub08421308 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08421308 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[16];
    int m_st;
    char m_p28[36];
    Sub08421308 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08421308");
};

void T08421308::trigger()
{
    CHBTrace trace(&trace08421308);
    trace.info(msgFmt08421308, name08421308);
    if (m_sub.m_state == 16) {
        hbAssertFailed(576, file08421308);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08421308, class08421308, name08421308);
        hbErrorMsg(579, file08421308, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(5)) {
                trace.info(msgAct08421308, s0b08421308, s0c08421308, s0a08421308);
                leave(5);
                (*(void (**)(char *))(*(char **)m_owner + 36))(m_owner);
                enter(14);
                m_st = 14;
            } else if (check(6)) {
                trace.info(msgAct08421308, s1b08421308, s1c08421308, s1a08421308);
                leave(6);
                (*(void (**)(char *))(*(char **)m_owner + 36))(m_owner);
                enter(14);
                m_st = 14;
            } else if (check(15)) {
                trace.info(msgAct08421308, s2b08421308, s2c08421308, s2a08421308);
                leave(15);
                (*(void (**)(char *))(*(char **)m_owner + 36))(m_owner);
                enter(14);
                m_st = 14;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08421308, stateNames08421308[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0842162c __asm__("d_09cdb51c");
extern const char name0842162c[] __asm__("s_0950d4f8");
extern const char file0842162c[] __asm__("s_0950c9d0");
extern const char msgIllegal0842162c[] __asm__("s_0950ca7c");
extern const char class0842162c[] __asm__("s_0950cab0");
extern const char msgNotProc0842162c[] __asm__("s_0950cac4");
extern const char msgFmt0842162c[] __asm__("s_0950ca54");
extern const char *const stateNames0842162c[] __asm__("d_0950d61c");
extern const char msgAct0842162c[] __asm__("s_0950ca2c");
extern const char s0a0842162c[] __asm__("s_0950c884");
extern const char s0b0842162c[] __asm__("s_0950c8a8");
extern const char s0c0842162c[] __asm__("s_0950c8bc");

struct Sub0842162c {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0842162c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[4];
    int m_st;
    char m_p16[48];
    Sub0842162c m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_0842162c");
};

void T0842162c::trigger()
{
    CHBTrace trace(&trace0842162c);
    trace.info(msgFmt0842162c, name0842162c);
    if (m_sub.m_state == 16) {
        hbAssertFailed(467, file0842162c);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0842162c, class0842162c, name0842162c);
        hbErrorMsg(470, file0842162c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(3)) {
                trace.info(msgAct0842162c, s0b0842162c, s0c0842162c, s0a0842162c);
                leave(3);
                (*(void (**)(char *))(*(char **)m_owner + 28))(m_owner);
                enter(4);
                m_st = 4;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0842162c, stateNames0842162c[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08421930 __asm__("d_09cdb51c");
extern const char name08421930[] __asm__("s_0950d524");
extern const char file08421930[] __asm__("s_0950c9d0");
extern const char msgIllegal08421930[] __asm__("s_0950ca7c");
extern const char class08421930[] __asm__("s_0950cab0");
extern const char msgNotProc08421930[] __asm__("s_0950cac4");
extern const char msgFmt08421930[] __asm__("s_0950ca54");
extern const char *const stateNames08421930[] __asm__("d_0950d61c");
extern const char msgAct08421930[] __asm__("s_0950ca2c");
extern const char s0a08421930[] __asm__("s_0950c884");
extern const char s0b08421930[] __asm__("s_0950c894");
extern const char s0c08421930[] __asm__("s_0950c8a8");

struct Sub08421930 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08421930 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[4];
    int m_st;
    char m_p16[48];
    Sub08421930 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08421930");
};

void T08421930::trigger()
{
    CHBTrace trace(&trace08421930);
    trace.info(msgFmt08421930, name08421930);
    if (m_sub.m_state == 16) {
        hbAssertFailed(333, file08421930);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08421930, class08421930, name08421930);
        hbErrorMsg(336, file08421930, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08421930, s0b08421930, s0c08421930, s0a08421930);
                leave(2);
                (*(void (**)(char *))(*(char **)m_owner + 20))(m_owner);
                enter(3);
                m_st = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08421930, stateNames08421930[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

