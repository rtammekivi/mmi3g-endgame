/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace08420c38 __asm__("d_09cdb51c");
extern const char name08420c38[] __asm__("s_0950d440");
extern const char file08420c38[] __asm__("s_0950c9d0");
extern const char msgIllegal08420c38[] __asm__("s_0950ca7c");
extern const char class08420c38[] __asm__("s_0950cab0");
extern const char msgNotProc08420c38[] __asm__("s_0950cac4");
extern const char msgFmt08420c38[] __asm__("s_0950ca54");
extern const char *const stateNames08420c38[] __asm__("d_0950d61c");
extern const char msgAct08420c38[] __asm__("s_0950ca2c");
extern const char s0a08420c38[] __asm__("s_0950c8f0");
extern const char s0b08420c38[] __asm__("s_0950c918");
extern const char s0c08420c38[] __asm__("s_0950c900");
extern const char s1a08420c38[] __asm__("s_0950c8f0");
extern const char s1b08420c38[] __asm__("s_0950c978");
extern const char s1c08420c38[] __asm__("s_0950c900");

struct Sub08420c38 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08420c38 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[24];
    int m_st;
    char m_p36[28];
    Sub08420c38 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08420c38");
};

void T08420c38::trigger()
{
    CHBTrace trace(&trace08420c38);
    trace.info(msgFmt08420c38, name08420c38);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1118, file08420c38);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08420c38, class08420c38, name08420c38);
        hbErrorMsg(1121, file08420c38, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(msgAct08420c38, s0b08420c38, s0c08420c38, s0a08420c38);
                leave(8);
                (*(void (**)(char *))(*(char **)m_owner + 60))(m_owner);
                enter(7);
                m_st = 7;
            } else if (check(13)) {
                trace.info(msgAct08420c38, s1b08420c38, s1c08420c38, s1a08420c38);
                leave(13);
                (*(void (**)(char *))(*(char **)m_owner + 60))(m_owner);
                enter(7);
                m_st = 7;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08420c38, stateNames08420c38[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08420ddc __asm__("d_09cdb51c");
extern const char name08420ddc[] __asm__("s_0950d458");
extern const char file08420ddc[] __asm__("s_0950c9d0");
extern const char msgIllegal08420ddc[] __asm__("s_0950ca7c");
extern const char class08420ddc[] __asm__("s_0950cab0");
extern const char msgNotProc08420ddc[] __asm__("s_0950cac4");
extern const char msgFmt08420ddc[] __asm__("s_0950ca54");
extern const char *const stateNames08420ddc[] __asm__("d_0950d61c");
extern const char msgAct08420ddc[] __asm__("s_0950ca2c");
extern const char s0a08420ddc[] __asm__("s_0950c8f0");
extern const char s0b08420ddc[] __asm__("s_0950c900");
extern const char s0c08420ddc[] __asm__("s_0950c918");
extern const char s1a08420ddc[] __asm__("s_0950c8f0");
extern const char s1b08420ddc[] __asm__("s_0950c978");
extern const char s1c08420ddc[] __asm__("s_0950c918");

struct Sub08420ddc {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08420ddc {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[24];
    int m_st;
    char m_p36[28];
    Sub08420ddc m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08420ddc");
};

void T08420ddc::trigger()
{
    CHBTrace trace(&trace08420ddc);
    trace.info(msgFmt08420ddc, name08420ddc);
    if (m_sub.m_state == 16) {
        hbAssertFailed(1041, file08420ddc);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08420ddc, class08420ddc, name08420ddc);
        hbErrorMsg(1044, file08420ddc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(7)) {
                trace.info(msgAct08420ddc, s0b08420ddc, s0c08420ddc, s0a08420ddc);
                leave(7);
                (*(void (**)(char *))(*(char **)m_owner + 56))(m_owner);
                enter(8);
                m_st = 8;
            } else if (check(13)) {
                trace.info(msgAct08420ddc, s1b08420ddc, s1c08420ddc, s1a08420ddc);
                leave(13);
                (*(void (**)(char *))(*(char **)m_owner + 56))(m_owner);
                enter(8);
                m_st = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08420ddc, stateNames08420ddc[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08420f80 __asm__("d_09cdb51c");
extern const char name08420f80[] __asm__("s_0950d46c");
extern const char file08420f80[] __asm__("s_0950c9d0");
extern const char msgIllegal08420f80[] __asm__("s_0950ca7c");
extern const char class08420f80[] __asm__("s_0950cab0");
extern const char msgNotProc08420f80[] __asm__("s_0950cac4");
extern const char msgFmt08420f80[] __asm__("s_0950ca54");
extern const char *const stateNames08420f80[] __asm__("d_0950d61c");
extern const char msgAct08420f80[] __asm__("s_0950ca2c");
extern const char s0a08420f80[] __asm__("s_0950c8f0");
extern const char s0b08420f80[] __asm__("s_0950c918");
extern const char s0c08420f80[] __asm__("s_0950c978");
extern const char s1a08420f80[] __asm__("s_0950c8f0");
extern const char s1b08420f80[] __asm__("s_0950c900");
extern const char s1c08420f80[] __asm__("s_0950c978");

struct Sub08420f80 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08420f80 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[24];
    int m_st;
    char m_p36[28];
    Sub08420f80 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_08420f80");
};

void T08420f80::trigger()
{
    CHBTrace trace(&trace08420f80);
    trace.info(msgFmt08420f80, name08420f80);
    if (m_sub.m_state == 16) {
        hbAssertFailed(964, file08420f80);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08420f80, class08420f80, name08420f80);
        hbErrorMsg(967, file08420f80, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(msgAct08420f80, s0b08420f80, s0c08420f80, s0a08420f80);
                leave(8);
                (*(void (**)(char *))(*(char **)m_owner + 52))(m_owner);
                enter(13);
                m_st = 13;
            } else if (check(7)) {
                trace.info(msgAct08420f80, s1b08420f80, s1c08420f80, s1a08420f80);
                leave(7);
                (*(void (**)(char *))(*(char **)m_owner + 52))(m_owner);
                enter(13);
                m_st = 13;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08420f80, stateNames08420f80[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0842178c __asm__("d_09cdb51c");
extern const char name0842178c[] __asm__("s_0950d510");
extern const char file0842178c[] __asm__("s_0950c9d0");
extern const char msgIllegal0842178c[] __asm__("s_0950ca7c");
extern const char class0842178c[] __asm__("s_0950cab0");
extern const char msgNotProc0842178c[] __asm__("s_0950cac4");
extern const char msgFmt0842178c[] __asm__("s_0950ca54");
extern const char *const stateNames0842178c[] __asm__("d_0950d61c");
extern const char msgAct0842178c[] __asm__("s_0950ca2c");
extern const char s0a0842178c[] __asm__("s_0950c884");
extern const char s0b0842178c[] __asm__("s_0950c8a8");
extern const char s0c0842178c[] __asm__("s_0950c894");
extern const char s1a0842178c[] __asm__("s_0950c884");
extern const char s1b0842178c[] __asm__("s_0950c8bc");
extern const char s1c0842178c[] __asm__("s_0950c894");

struct Sub0842178c {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T0842178c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p8[4];
    int m_st;
    char m_p16[48];
    Sub0842178c m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_0842178c");
};

void T0842178c::trigger()
{
    CHBTrace trace(&trace0842178c);
    trace.info(msgFmt0842178c, name0842178c);
    if (m_sub.m_state == 16) {
        hbAssertFailed(390, file0842178c);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0842178c, class0842178c, name0842178c);
        hbErrorMsg(393, file0842178c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(3)) {
                trace.info(msgAct0842178c, s0b0842178c, s0c0842178c, s0a0842178c);
                leave(3);
                (*(void (**)(char *))(*(char **)m_owner + 24))(m_owner);
                enter(2);
                m_st = 2;
            } else if (check(4)) {
                trace.info(msgAct0842178c, s1b0842178c, s1c0842178c, s1a0842178c);
                leave(4);
                (*(void (**)(char *))(*(char **)m_owner + 24))(m_owner);
                enter(2);
                m_st = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0842178c, stateNames0842178c[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

