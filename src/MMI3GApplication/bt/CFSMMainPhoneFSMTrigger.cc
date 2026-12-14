/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#define S(x) ((const char *)(x))
extern const CHBTraceInfo tr0841a87c __asm__("d_09cdb51c");
extern const char *const names0841a87c[] __asm__("d_0950d61c");
class T0841a87c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841a87c");
};
void T0841a87c::trigger()
{
    CHBTrace trace(&tr0841a87c);
    trace.info(S(0x950ca54), S(0x950cb34));
    if (m_state == 16) {
        hbAssertFailed(5471, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cb34));
        hbErrorMsg(5474, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner + 504))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841a87c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841ab0c __asm__("d_09cdb51c");
extern const char *const names0841ab0c[] __asm__("d_0950d61c");
class T0841ab0c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841ab0c");
};
void T0841ab0c::trigger()
{
    CHBTrace trace(&tr0841ab0c);
    trace.info(S(0x950ca54), S(0x950cb60));
    if (m_state == 16) {
        hbAssertFailed(5367, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cb60));
        hbErrorMsg(5370, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 496))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841ab0c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841b0c4 __asm__("d_09cdb51c");
extern const char *const names0841b0c4[] __asm__("d_0950d61c");
class T0841b0c4 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841b0c4");
};
void T0841b0c4::trigger()
{
    CHBTrace trace(&tr0841b0c4);
    trace.info(S(0x950ca54), S(0x950cbf0));
    if (m_state == 16) {
        hbAssertFailed(5129, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cbf0));
        hbErrorMsg(5132, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 472))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841b0c4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841b7ec __asm__("d_09cdb51c");
extern const char *const names0841b7ec[] __asm__("d_0950d61c");
class T0841b7ec {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841b7ec");
};
void T0841b7ec::trigger()
{
    CHBTrace trace(&tr0841b7ec);
    trace.info(S(0x950ca54), S(0x950cccc));
    if (m_state == 16) {
        hbAssertFailed(4839, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cccc));
        hbErrorMsg(4842, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 444))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841b7ec[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841bc00 __asm__("d_09cdb51c");
extern const char *const names0841bc00[] __asm__("d_0950d61c");
class T0841bc00 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841bc00");
};
void T0841bc00::trigger()
{
    CHBTrace trace(&tr0841bc00);
    trace.info(S(0x950ca54), S(0x950cd10));
    if (m_state == 16) {
        hbAssertFailed(4668, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cd10));
        hbErrorMsg(4671, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 428))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841bc00[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841c170 __asm__("d_09cdb51c");
extern const char *const names0841c170[] __asm__("d_0950d61c");
class T0841c170 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841c170");
};
void T0841c170::trigger()
{
    CHBTrace trace(&tr0841c170);
    trace.info(S(0x950ca54), S(0x950cdd4));
    if (m_state == 16) {
        hbAssertFailed(4445, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cdd4));
        hbErrorMsg(4448, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(S(0x950ca2c), S(0x950c918), S(0x950c918), S(0x950c8f0));
                (*(void (**)(char *))(*(char **)m_owner + 408))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841c170[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841c578 __asm__("d_09cdb51c");
extern const char *const names0841c578[] __asm__("d_0950d61c");
class T0841c578 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841c578");
};
void T0841c578::trigger()
{
    CHBTrace trace(&tr0841c578);
    trace.info(S(0x950ca54), S(0x950ce34));
    if (m_state == 16) {
        hbAssertFailed(4274, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ce34));
        hbErrorMsg(4277, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 396))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841c578[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841c858 __asm__("d_09cdb51c");
extern const char *const names0841c858[] __asm__("d_0950d61c");
class T0841c858 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841c858");
};
void T0841c858::trigger()
{
    CHBTrace trace(&tr0841c858);
    trace.info(S(0x950ca54), S(0x950ce8c));
    if (m_state == 16) {
        hbAssertFailed(4155, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ce8c));
        hbErrorMsg(4158, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(S(0x950ca2c), S(0x950c918), S(0x950c918), S(0x950c8f0));
                (*(void (**)(char *))(*(char **)m_owner + 308))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841c858[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841c99c __asm__("d_09cdb51c");
extern const char *const names0841c99c[] __asm__("d_0950d61c");
class T0841c99c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841c99c");
};
void T0841c99c::trigger()
{
    CHBTrace trace(&tr0841c99c);
    trace.info(S(0x950ca54), S(0x950ce9c));
    if (m_state == 16) {
        hbAssertFailed(4103, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ce9c));
        hbErrorMsg(4106, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 304))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841c99c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841cae0 __asm__("d_09cdb51c");
extern const char *const names0841cae0[] __asm__("d_0950d61c");
class T0841cae0 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841cae0");
};
void T0841cae0::trigger()
{
    CHBTrace trace(&tr0841cae0);
    trace.info(S(0x950ca54), S(0x950ceac));
    if (m_state == 16) {
        hbAssertFailed(4051, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ceac));
        hbErrorMsg(4054, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 300))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841cae0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841cc24 __asm__("d_09cdb51c");
extern const char *const names0841cc24[] __asm__("d_0950d61c");
class T0841cc24 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841cc24");
};
void T0841cc24::trigger()
{
    CHBTrace trace(&tr0841cc24);
    trace.info(S(0x950ca54), S(0x950cec0));
    if (m_state == 16) {
        hbAssertFailed(3999, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cec0));
        hbErrorMsg(4002, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 296))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841cc24[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841cd68 __asm__("d_09cdb51c");
extern const char *const names0841cd68[] __asm__("d_0950d61c");
class T0841cd68 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841cd68");
};
void T0841cd68::trigger()
{
    CHBTrace trace(&tr0841cd68);
    trace.info(S(0x950ca54), S(0x950ced4));
    if (m_state == 16) {
        hbAssertFailed(3947, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ced4));
        hbErrorMsg(3950, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 292))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841cd68[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841ceac __asm__("d_09cdb51c");
extern const char *const names0841ceac[] __asm__("d_0950d61c");
class T0841ceac {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841ceac");
};
void T0841ceac::trigger()
{
    CHBTrace trace(&tr0841ceac);
    trace.info(S(0x950ca54), S(0x950cee4));
    if (m_state == 16) {
        hbAssertFailed(3895, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cee4));
        hbErrorMsg(3898, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 288))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841ceac[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841cff0 __asm__("d_09cdb51c");
extern const char *const names0841cff0[] __asm__("d_0950d61c");
class T0841cff0 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841cff0");
};
void T0841cff0::trigger()
{
    CHBTrace trace(&tr0841cff0);
    trace.info(S(0x950ca54), S(0x950cef8));
    if (m_state == 16) {
        hbAssertFailed(3843, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cef8));
        hbErrorMsg(3846, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner + 284))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841cff0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841d404 __asm__("d_09cdb51c");
extern const char *const names0841d404[] __asm__("d_0950d61c");
class T0841d404 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841d404");
};
void T0841d404::trigger()
{
    CHBTrace trace(&tr0841d404);
    trace.info(S(0x950ca54), S(0x950cf50));
    if (m_state == 16) {
        hbAssertFailed(3672, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cf50));
        hbErrorMsg(3675, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(S(0x950ca2c), S(0x950c918), S(0x950c918), S(0x950c8f0));
                (*(void (**)(char *))(*(char **)m_owner + 268))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841d404[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841d548 __asm__("d_09cdb51c");
extern const char *const names0841d548[] __asm__("d_0950d61c");
class T0841d548 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841d548");
};
void T0841d548::trigger()
{
    CHBTrace trace(&tr0841d548);
    trace.info(S(0x950ca54), S(0x950cf60));
    if (m_state == 16) {
        hbAssertFailed(3620, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cf60));
        hbErrorMsg(3623, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(S(0x950ca2c), S(0x950c918), S(0x950c918), S(0x950c8f0));
                (*(void (**)(char *))(*(char **)m_owner + 264))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841d548[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841d68c __asm__("d_09cdb51c");
extern const char *const names0841d68c[] __asm__("d_0950d61c");
class T0841d68c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841d68c");
};
void T0841d68c::trigger()
{
    CHBTrace trace(&tr0841d68c);
    trace.info(S(0x950ca54), S(0x950cf6c));
    if (m_state == 16) {
        hbAssertFailed(3568, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cf6c));
        hbErrorMsg(3571, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(S(0x950ca2c), S(0x950c918), S(0x950c918), S(0x950c8f0));
                (*(void (**)(char *))(*(char **)m_owner + 260))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841d68c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841d7d0 __asm__("d_09cdb51c");
extern const char *const names0841d7d0[] __asm__("d_0950d61c");
class T0841d7d0 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_0841d7d0");
};
void T0841d7d0::trigger()
{
    CHBTrace trace(&tr0841d7d0);
    trace.info(S(0x950ca54), S(0x950cf80));
    if (m_state == 16) {
        hbAssertFailed(3516, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cf80));
        hbErrorMsg(3519, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trace.info(S(0x950ca2c), S(0x950c918), S(0x950c918), S(0x950c8f0));
                (*(void (**)(char *))(*(char **)m_owner + 256))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841d7d0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
