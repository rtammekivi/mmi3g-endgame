/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo tr0921afb0 __asm__("d_09d834c8");
extern const char *const names0921afb0[] __asm__("d_099e4dd4");
class F0921afb0 {
public:
    void trigger() __asm__("FUN_0921afb0");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921afb0::trigger()
{
    CHBTrace trace(&tr0921afb0);
    trace.info((const char *)0x99e4740, (const char *)0x99e475c);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1568, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e4774);
        hbErrorMsg(1571, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(16)) {
                transition(0, 16, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921afb0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b378 __asm__("d_09d834c8");
extern const char *const names0921b378[] __asm__("d_099e4dd4");
class F0921b378 {
public:
    void trigger() __asm__("FUN_0921b378");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921b378::trigger()
{
    CHBTrace trace(&tr0921b378);
    trace.info((const char *)0x99e4740, (const char *)0x99e4864);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1416, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e487c);
        hbErrorMsg(1419, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(7)) {
                transition(5, 7, 12);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921b378[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b5f4 __asm__("d_09d834c8");
extern const char *const names0921b5f4[] __asm__("d_099e4dd4");
class F0921b5f4 {
public:
    void trigger() __asm__("FUN_0921b5f4");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921b5f4::trigger()
{
    CHBTrace trace(&tr0921b5f4);
    trace.info((const char *)0x99e4740, (const char *)0x99e48d0);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1316, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e48ec);
        hbErrorMsg(1319, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                transition(5, 11, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921b5f4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b720 __asm__("d_09d834c8");
extern const char *const names0921b720[] __asm__("d_099e4dd4");
class F0921b720 {
public:
    void trigger() __asm__("FUN_0921b720");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921b720::trigger()
{
    CHBTrace trace(&tr0921b720);
    trace.info((const char *)0x99e4740, (const char *)0x99e4910);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1211, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e4928);
        hbErrorMsg(1214, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                transition(3, 5, 14);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921b720[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b84c __asm__("d_09d834c8");
extern const char *const names0921b84c[] __asm__("d_099e4dd4");
class F0921b84c {
public:
    void trigger() __asm__("FUN_0921b84c");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921b84c::trigger()
{
    CHBTrace trace(&tr0921b84c);
    trace.info((const char *)0x99e4740, (const char *)0x99e4948);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1061, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e495c);
        hbErrorMsg(1064, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(14)) {
                transition(3, 14, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921b84c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b978 __asm__("d_09d834c8");
extern const char *const names0921b978[] __asm__("d_099e4dd4");
class F0921b978 {
public:
    void trigger() __asm__("FUN_0921b978");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921b978::trigger()
{
    CHBTrace trace(&tr0921b978);
    trace.info((const char *)0x99e497c, (const char *)0x99e4994);
    if (m_sub.m_state == 17) {
        hbAssertFailed(887, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e49ac);
        hbErrorMsg(890, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(12)) {
                transition(5, 12, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921b978[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921bbec __asm__("d_09d834c8");
extern const char *const names0921bbec[] __asm__("d_099e4dd4");
class F0921bbec {
public:
    void trigger() __asm__("FUN_0921bbec");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921bbec::trigger()
{
    CHBTrace trace(&tr0921bbec);
    trace.info((const char *)0x99e497c, (const char *)0x99e4a14);
    if (m_sub.m_state == 17) {
        hbAssertFailed(787, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e4a28);
        hbErrorMsg(790, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                transition(3, 13, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921bbec[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921bdc0 __asm__("d_09d834c8");
extern const char *const names0921bdc0[] __asm__("d_099e4dd4");
class F0921bdc0 {
public:
    void trigger() __asm__("FUN_0921bdc0");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921bdc0::trigger()
{
    CHBTrace trace(&tr0921bdc0);
    trace.info((const char *)0x99e4a90, (const char *)0x99e4aa8);
    if (m_sub.m_state == 17) {
        hbAssertFailed(686, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e4aa8);
        hbErrorMsg(689, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(16)) {
                transition(0, 16, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921bdc0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921c2f0 __asm__("d_09d834c8");
extern const char *const names0921c2f0[] __asm__("d_099e4dd4");
class F0921c2f0 {
public:
    void trigger() __asm__("FUN_0921c2f0");
    int isInState(int s) __asm__("FUN_0921aa78");
    void transition(int p, int f, int t) __asm__("FUN_0921ac54");
private:
    char m_0[64];
    struct {
        char m_0[44];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921c2f0::trigger()
{
    CHBTrace trace(&tr0921c2f0);
    trace.info((const char *)0x99e4a90, (const char *)0x99e4b74);
    if (m_sub.m_state == 17) {
        hbAssertFailed(366, (const char *)0x99e46b0);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e4794, (const char *)0x99e47c8, (const char *)0x99e4b74);
        hbErrorMsg(369, (const char *)0x99e46b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(12)) {
                transition(5, 12, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e47d8, names0921c2f0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921e740 __asm__("d_09d834e4");
extern const char *const names0921e740[] __asm__("d_099e5928");
class F0921e740 {
public:
    void trigger() __asm__("FUN_0921e740");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921e740::trigger()
{
    CHBTrace trace(&tr0921e740);
    trace.info((const char *)0x99e528c, (const char *)0x99e54d0);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2707, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e54e8);
        hbErrorMsg(2710, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(28)) {
                transition(1, 28, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921e740[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921e86c __asm__("d_09d834e4");
extern const char *const names0921e86c[] __asm__("d_099e5928");
class F0921e86c {
public:
    void trigger() __asm__("FUN_0921e86c");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921e86c::trigger()
{
    CHBTrace trace(&tr0921e86c);
    trace.info((const char *)0x99e528c, (const char *)0x99e550c);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2659, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e5514);
        hbErrorMsg(2662, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(14)) {
                transition(12, 14, 16);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921e86c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921e998 __asm__("d_09d834e4");
extern const char *const names0921e998[] __asm__("d_099e5928");
class F0921e998 {
public:
    void trigger() __asm__("FUN_0921e998");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921e998::trigger()
{
    CHBTrace trace(&tr0921e998);
    trace.info((const char *)0x99e528c, (const char *)0x99e5524);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2611, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e552c);
        hbErrorMsg(2614, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(14)) {
                transition(12, 14, 15);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921e998[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921eac4 __asm__("d_09d834e4");
extern const char *const names0921eac4[] __asm__("d_099e5928");
class F0921eac4 {
public:
    void trigger() __asm__("FUN_0921eac4");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921eac4::trigger()
{
    CHBTrace trace(&tr0921eac4);
    trace.info((const char *)0x99e528c, (const char *)0x99e553c);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2563, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e5548);
        hbErrorMsg(2566, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(12)) {
                transition(1, 12, 17);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921eac4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921ebf0 __asm__("d_09d834e4");
extern const char *const names0921ebf0[] __asm__("d_099e5928");
class F0921ebf0 {
public:
    void trigger() __asm__("FUN_0921ebf0");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921ebf0::trigger()
{
    CHBTrace trace(&tr0921ebf0);
    trace.info((const char *)0x99e528c, (const char *)0x99e5560);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2515, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e556c);
        hbErrorMsg(2518, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(30)) {
                transition(0, 30, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921ebf0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921ed1c __asm__("d_09d834e4");
extern const char *const names0921ed1c[] __asm__("d_099e5928");
class F0921ed1c {
public:
    void trigger() __asm__("FUN_0921ed1c");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921ed1c::trigger()
{
    CHBTrace trace(&tr0921ed1c);
    trace.info((const char *)0x99e528c, (const char *)0x99e5580);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2467, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e5590);
        hbErrorMsg(2470, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(24)) {
                transition(1, 24, 25);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921ed1c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921ee48 __asm__("d_09d834e4");
extern const char *const names0921ee48[] __asm__("d_099e5928");
class F0921ee48 {
public:
    void trigger() __asm__("FUN_0921ee48");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921ee48::trigger()
{
    CHBTrace trace(&tr0921ee48);
    trace.info((const char *)0x99e528c, (const char *)0x99e55ac);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2419, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e55c0);
        hbErrorMsg(2422, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(20)) {
                transition(1, 20, 19);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921ee48[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921ef74 __asm__("d_09d834e4");
extern const char *const names0921ef74[] __asm__("d_099e5928");
class F0921ef74 {
public:
    void trigger() __asm__("FUN_0921ef74");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921ef74::trigger()
{
    CHBTrace trace(&tr0921ef74);
    trace.info((const char *)0x99e528c, (const char *)0x99e55dc);
    if (m_sub.m_state == 31) {
        hbAssertFailed(2146, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e55e4);
        hbErrorMsg(2149, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(1, 9, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921ef74[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f214 __asm__("d_09d834e4");
extern const char *const names0921f214[] __asm__("d_099e5928");
class F0921f214 {
public:
    void trigger() __asm__("FUN_0921f214");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921f214::trigger()
{
    CHBTrace trace(&tr0921f214);
    trace.info((const char *)0x99e5400, (const char *)0x99e5608);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1751, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e5608);
        hbErrorMsg(1754, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(29)) {
                transition(0, 29, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921f214[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f33c __asm__("d_09d834e4");
extern const char *const names0921f33c[] __asm__("d_099e5928");
class F0921f33c {
public:
    void trigger() __asm__("FUN_0921f33c");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921f33c::trigger()
{
    CHBTrace trace(&tr0921f33c);
    trace.info((const char *)0x99e5400, (const char *)0x99e5618);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1510, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e5618);
        hbErrorMsg(1513, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(20)) {
                transition(1, 20, 19);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921f33c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f464 __asm__("d_09d834e4");
extern const char *const names0921f464[] __asm__("d_099e5928");
class F0921f464 {
public:
    void trigger() __asm__("FUN_0921f464");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921f464::trigger()
{
    CHBTrace trace(&tr0921f464);
    trace.info((const char *)0x99e5400, (const char *)0x99e5630);
    if (m_sub.m_state == 31) {
        hbAssertFailed(1118, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e5630);
        hbErrorMsg(1121, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(25)) {
                transition(1, 25, 26);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921f464[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f58c __asm__("d_09d834e4");
extern const char *const names0921f58c[] __asm__("d_099e5928");
class F0921f58c {
public:
    void trigger() __asm__("FUN_0921f58c");
    int isInState(int s) __asm__("FUN_0921d560");
    void transition(int p, int f, int t) __asm__("FUN_0921e6ac");
private:
    char m_0[124];
    struct {
        char m_0[40];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F0921f58c::trigger()
{
    CHBTrace trace(&tr0921f58c);
    trace.info((const char *)0x99e5400, (const char *)0x99e5650);
    if (m_sub.m_state == 31) {
        hbAssertFailed(698, (const char *)0x99e5248);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e52d4, (const char *)0x99e5308, (const char *)0x99e5650);
        hbErrorMsg(701, (const char *)0x99e5248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(6)) {
                transition(1, 6, 11);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e5324, names0921f58c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
