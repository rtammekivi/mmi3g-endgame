/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#define S(x) ((const char *)(x))
extern const CHBTraceInfo tr0841a438 __asm__("d_09cdb51c");
extern const char *const names0841a438[] __asm__("d_0950d61c");
class F0841a438 {
public:
    void trigger() __asm__("FUN_0841a438");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841a438::trigger()
{
    CHBTrace trace(&tr0841a438);
    trace.info(S(0x950ca54), S(0x950ca6c));
    if (m_state == 16) {
        hbAssertFailed(5642, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ca6c));
        hbErrorMsg(5645, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner_4 + 520))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 524))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841a438[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841a700 __asm__("d_09cdb51c");
extern const char *const names0841a700[] __asm__("d_0950d61c");
class F0841a700 {
public:
    void trigger() __asm__("FUN_0841a700");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841a700::trigger()
{
    CHBTrace trace(&tr0841a700);
    trace.info(S(0x950ca54), S(0x950cb10));
    if (m_state == 16) {
        hbAssertFailed(5523, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cb10));
        hbErrorMsg(5526, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner_4 + 508))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 512))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841a700[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841af40 __asm__("d_09cdb51c");
extern const char *const names0841af40[] __asm__("d_0950d61c");
class F0841af40 {
public:
    void trigger(int a1) __asm__("FUN_0841af40");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841af40::trigger(int a1)
{
    CHBTrace trace(&tr0841af40);
    trace.info(S(0x950ca54), S(0x950cbd4));
    if (m_state == 16) {
        hbAssertFailed(5181, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cbd4));
        hbErrorMsg(5184, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 476))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 480))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841af40[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841ba7c __asm__("d_09cdb51c");
extern const char *const names0841ba7c[] __asm__("d_0950d61c");
class F0841ba7c {
public:
    void trigger(int a1) __asm__("FUN_0841ba7c");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841ba7c::trigger(int a1)
{
    CHBTrace trace(&tr0841ba7c);
    trace.info(S(0x950ca54), S(0x950ccfc));
    if (m_state == 16) {
        hbAssertFailed(4720, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ccfc));
        hbErrorMsg(4723, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 432))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 436))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841ba7c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841c2b4 __asm__("d_09cdb51c");
extern const char *const names0841c2b4[] __asm__("d_0950d61c");
class F0841c2b4 {
public:
    void trigger() __asm__("FUN_0841c2b4");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841c2b4::trigger()
{
    CHBTrace trace(&tr0841c2b4);
    trace.info(S(0x950ca54), S(0x950cdec));
    if (m_state == 16) {
        hbAssertFailed(4378, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cdec));
        hbErrorMsg(4381, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(S(0x950ca2c), S(0x950c8a8), S(0x950c8a8), S(0x950c884));
                (*(void (**)(char *))(*(char **)m_owner_4 + 404))(m_owner_4);
            } else if (isInState(4)) {
                trace.info(S(0x950ca2c), S(0x950c8bc), S(0x950c8bc), S(0x950c884));
                (*(void (**)(char *))(*(char **)m_owner_4 + 404))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841c2b4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841d280 __asm__("d_09cdb51c");
extern const char *const names0841d280[] __asm__("d_0950d61c");
class F0841d280 {
public:
    void trigger(int a1) __asm__("FUN_0841d280");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841d280::trigger(int a1)
{
    CHBTrace trace(&tr0841d280);
    trace.info(S(0x950ca54), S(0x950cf34));
    if (m_state == 16) {
        hbAssertFailed(3724, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cf34));
        hbErrorMsg(3727, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 272))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 280))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841d280[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841da60 __asm__("d_09cdb51c");
extern const char *const names0841da60[] __asm__("d_0950d61c");
class F0841da60 {
public:
    void trigger(int a1) __asm__("FUN_0841da60");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841da60::trigger(int a1)
{
    CHBTrace trace(&tr0841da60);
    trace.info(S(0x950ca54), S(0x950cfb8));
    if (m_state == 16) {
        hbAssertFailed(3397, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cfb8));
        hbErrorMsg(3400, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 244))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 252))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841da60[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841dd30 __asm__("d_09cdb51c");
extern const char *const names0841dd30[] __asm__("d_0950d61c");
class F0841dd30 {
public:
    void trigger(int a1) __asm__("FUN_0841dd30");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841dd30::trigger(int a1)
{
    CHBTrace trace(&tr0841dd30);
    trace.info(S(0x950ca54), S(0x950cff4));
    if (m_state == 16) {
        hbAssertFailed(3278, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cff4));
        hbErrorMsg(3281, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 232))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 240))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841dd30[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e000 __asm__("d_09cdb51c");
extern const char *const names0841e000[] __asm__("d_0950d61c");
class F0841e000 {
public:
    void trigger() __asm__("FUN_0841e000");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841e000::trigger()
{
    CHBTrace trace(&tr0841e000);
    trace.info(S(0x950ca54), S(0x950d038));
    if (m_state == 16) {
        hbAssertFailed(3159, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d038));
        hbErrorMsg(3162, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner_4 + 220))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 228))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e000[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e2c8 __asm__("d_09cdb51c");
extern const char *const names0841e2c8[] __asm__("d_0950d61c");
class F0841e2c8 {
public:
    void trigger() __asm__("FUN_0841e2c8");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841e2c8::trigger()
{
    CHBTrace trace(&tr0841e2c8);
    trace.info(S(0x950ca54), S(0x950d070));
    if (m_state == 16) {
        hbAssertFailed(3040, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d070));
        hbErrorMsg(3043, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner_4 + 208))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 216))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e2c8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e590 __asm__("d_09cdb51c");
extern const char *const names0841e590[] __asm__("d_0950d61c");
class F0841e590 {
public:
    void trigger() __asm__("FUN_0841e590");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841e590::trigger()
{
    CHBTrace trace(&tr0841e590);
    trace.info(S(0x950ca54), S(0x950d0ac));
    if (m_state == 16) {
        hbAssertFailed(2921, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d0ac));
        hbErrorMsg(2924, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner_4 + 196))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 204))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e590[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e858 __asm__("d_09cdb51c");
extern const char *const names0841e858[] __asm__("d_0950d61c");
class F0841e858 {
public:
    void trigger() __asm__("FUN_0841e858");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841e858::trigger()
{
    CHBTrace trace(&tr0841e858);
    trace.info(S(0x950ca54), S(0x950d0f4));
    if (m_state == 16) {
        hbAssertFailed(2802, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d0f4));
        hbErrorMsg(2805, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner_4 + 184))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 192))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e858[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e9d4 __asm__("d_09cdb51c");
extern const char *const names0841e9d4[] __asm__("d_0950d61c");
class F0841e9d4 {
public:
    void trigger(int a1) __asm__("FUN_0841e9d4");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841e9d4::trigger(int a1)
{
    CHBTrace trace(&tr0841e9d4);
    trace.info(S(0x950ca54), S(0x950d10c));
    if (m_state == 16) {
        hbAssertFailed(2750, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d10c));
        hbErrorMsg(2753, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 176))(m_owner_4, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e9d4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841eb20 __asm__("d_09cdb51c");
extern const char *const names0841eb20[] __asm__("d_0950d61c");
class F0841eb20 {
public:
    void trigger(int a1) __asm__("FUN_0841eb20");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841eb20::trigger(int a1)
{
    CHBTrace trace(&tr0841eb20);
    trace.info(S(0x950ca54), S(0x950d138));
    if (m_state == 16) {
        hbAssertFailed(2683, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d138));
        hbErrorMsg(2686, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 172))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 180))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841eb20[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841eca0 __asm__("d_09cdb51c");
extern const char *const names0841eca0[] __asm__("d_0950d61c");
class F0841eca0 {
public:
    void trigger(int a1) __asm__("FUN_0841eca0");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841eca0::trigger(int a1)
{
    CHBTrace trace(&tr0841eca0);
    trace.info(S(0x950ca54), S(0x950d15c));
    if (m_state == 16) {
        hbAssertFailed(2631, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d15c));
        hbErrorMsg(2634, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 168))(m_owner_4, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841eca0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841edec __asm__("d_09cdb51c");
extern const char *const names0841edec[] __asm__("d_0950d61c");
class F0841edec {
public:
    void trigger(int a1) __asm__("FUN_0841edec");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841edec::trigger(int a1)
{
    CHBTrace trace(&tr0841edec);
    trace.info(S(0x950ca54), S(0x950d180));
    if (m_state == 16) {
        hbAssertFailed(2579, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d180));
        hbErrorMsg(2582, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 164))(m_owner_4, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841edec[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841ef38 __asm__("d_09cdb51c");
extern const char *const names0841ef38[] __asm__("d_0950d61c");
class F0841ef38 {
public:
    void trigger(int a1) __asm__("FUN_0841ef38");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841ef38::trigger(int a1)
{
    CHBTrace trace(&tr0841ef38);
    trace.info(S(0x950ca54), S(0x950d1a0));
    if (m_state == 16) {
        hbAssertFailed(2512, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d1a0));
        hbErrorMsg(2515, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 160))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 144))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841ef38[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841f0b8 __asm__("d_09cdb51c");
extern const char *const names0841f0b8[] __asm__("d_0950d61c");
class F0841f0b8 {
public:
    void trigger() __asm__("FUN_0841f0b8");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841f0b8::trigger()
{
    CHBTrace trace(&tr0841f0b8);
    trace.info(S(0x950ca54), S(0x950d1c0));
    if (m_state == 16) {
        hbAssertFailed(2445, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d1c0));
        hbErrorMsg(2448, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *))(*(char **)m_owner_4 + 156))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 144))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841f0b8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841f230 __asm__("d_09cdb51c");
extern const char *const names0841f230[] __asm__("d_0950d61c");
class F0841f230 {
public:
    void trigger(int a1) __asm__("FUN_0841f230");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841f230::trigger(int a1)
{
    CHBTrace trace(&tr0841f230);
    trace.info(S(0x950ca54), S(0x950d1d0));
    if (m_state == 16) {
        hbAssertFailed(2393, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d1d0));
        hbErrorMsg(2396, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 152))(m_owner_4, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841f230[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841f37c __asm__("d_09cdb51c");
extern const char *const names0841f37c[] __asm__("d_0950d61c");
class F0841f37c {
public:
    void trigger(int a1) __asm__("FUN_0841f37c");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841f37c::trigger(int a1)
{
    CHBTrace trace(&tr0841f37c);
    trace.info(S(0x950ca54), S(0x950d1f4));
    if (m_state == 16) {
        hbAssertFailed(2341, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d1f4));
        hbErrorMsg(2344, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 148))(m_owner_4, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841f37c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841f4c8 __asm__("d_09cdb51c");
extern const char *const names0841f4c8[] __asm__("d_0950d61c");
class F0841f4c8 {
public:
    void trigger(int a1) __asm__("FUN_0841f4c8");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841f4c8::trigger(int a1)
{
    CHBTrace trace(&tr0841f4c8);
    trace.info(S(0x950ca54), S(0x950d220));
    if (m_state == 16) {
        hbAssertFailed(2274, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d220));
        hbErrorMsg(2277, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x950ca2c), S(0x950c950), S(0x950c950), S(0x950c93c));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 140))(m_owner_4, a1);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 144))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841f4c8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841f648 __asm__("d_09cdb51c");
extern const char *const names0841f648[] __asm__("d_0950d61c");
class F0841f648 {
public:
    void trigger(int a1) __asm__("FUN_0841f648");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841f648::trigger(int a1)
{
    CHBTrace trace(&tr0841f648);
    trace.info(S(0x950ca54), S(0x950d23c));
    if (m_state == 16) {
        hbAssertFailed(2222, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d23c));
        hbErrorMsg(2225, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 136))(m_owner_4, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841f648[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841f794 __asm__("d_09cdb51c");
extern const char *const names0841f794[] __asm__("d_0950d61c");
class F0841f794 {
public:
    void trigger(int a1) __asm__("FUN_0841f794");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0841f794::trigger(int a1)
{
    CHBTrace trace(&tr0841f794);
    trace.info(S(0x950ca54), S(0x950d268));
    if (m_state == 16) {
        hbAssertFailed(2170, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d268));
        hbErrorMsg(2173, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner_4 + 128))(m_owner_4, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841f794[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr084206f0 __asm__("d_09cdb51c");
extern const char *const names084206f0[] __asm__("d_0950d61c");
class F084206f0 {
public:
    void trigger() __asm__("FUN_084206f0");
    int isInState(int s) __asm__("FUN_0841a240");
    char m_pad0[4];
    char *m_owner_4;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F084206f0::trigger()
{
    CHBTrace trace(&tr084206f0);
    trace.info(S(0x950ca54), S(0x950d3dc));
    if (m_state == 16) {
        hbAssertFailed(1351, S(0x950c9d0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d3dc));
        hbErrorMsg(1354, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(8)) {
                trace.info(S(0x950ca2c), S(0x950c918), S(0x950c918), S(0x950c8f0));
                (*(void (**)(char *))(*(char **)m_owner_4 + 76))(m_owner_4);
            } else if (isInState(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *))(*(char **)m_owner_4 + 280))(m_owner_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names084206f0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0881c11c __asm__("d_09cfc71c");
extern const char *const names0881c11c[] __asm__("d_096570c8");
class F0881c11c {
public:
    void trigger() __asm__("FUN_0881c11c");
    int isInState(int s) __asm__("FUN_0881a738");
    void call1_0881a4d8(int s) __asm__("FUN_0881a4d8");
    void call1_0881a774(int s) __asm__("FUN_0881a774");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F0881c11c::trigger()
{
    CHBTrace trace(&tr0881c11c);
    trace.info(S(0x9656bdc), S(0x9656c6c));
    if (m_state == 31) {
        hbAssertFailed(2172, S(0x9656800));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96568dc), S(0x9656910), S(0x9656c6c));
        hbErrorMsg(2175, S(0x9656800), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(12)) {
                trace.info(S(0x9656860), S(0x9656648), S(0x96565a0), S(0x9656570));
                call1_0881a774(12);
                (*(void (**)(char *))(*(char **)m_owner_32 + 124))(m_owner_32);
                call1_0881a4d8(4);
                m_act_40 = 4;
            } else if (isInState(4)) {
                trace.info(S(0x9656860), S(0x96565a0), S(0x96565a0), S(0x9656570));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x965691c), names0881c11c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0881c680 __asm__("d_09cfc71c");
extern const char *const names0881c680[] __asm__("d_096570c8");
class F0881c680 {
public:
    void trigger(int a1) __asm__("FUN_0881c680");
    int isInState(int s) __asm__("FUN_0881a738");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[128];
    int m_state;
    int m_inAction;
};
void F0881c680::trigger(int a1)
{
    CHBTrace trace(&tr0881c680);
    trace.info(S(0x9656bdc), S(0x9656da0));
    if (m_state == 31) {
        hbAssertFailed(1772, S(0x9656800));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96568dc), S(0x9656910), S(0x9656da0));
        hbErrorMsg(1775, S(0x9656800), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x9656860), S(0x9656570), S(0x9656570), S(0x9656564));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 84))(m_owner_32, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x965691c), names0881c680[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0881d380 __asm__("d_09cfc71c");
extern const char *const names0881d380[] __asm__("d_096570c8");
class F0881d380 {
public:
    void trigger() __asm__("FUN_0881d380");
    int isInState(int s) __asm__("FUN_0881a738");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[128];
    int m_state;
    int m_inAction;
};
void F0881d380::trigger()
{
    CHBTrace trace(&tr0881d380);
    trace.info(S(0x9656bdc), S(0x9656ea4));
    if (m_state == 31) {
        hbAssertFailed(1154, S(0x9656800));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96568dc), S(0x9656910), S(0x9656ea4));
        hbErrorMsg(1157, S(0x9656800), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(S(0x9656860), S(0x96565ac), S(0x96565ac), S(0x96565a0));
                (*(void (**)(char *))(*(char **)m_owner_32 + 48))(m_owner_32);
            } else if (isInState(4)) {
                trace.info(S(0x9656860), S(0x96565a0), S(0x96565a0), S(0x9656570));
                (*(void (**)(char *))(*(char **)m_owner_32 + 48))(m_owner_32);
            } else if (isInState(1)) {
                trace.info(S(0x9656860), S(0x9656570), S(0x9656570), S(0x9656564));
                (*(void (**)(char *))(*(char **)m_owner_32 + 24))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x965691c), names0881d380[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0881db94 __asm__("d_09cfc71c");
extern const char *const names0881db94[] __asm__("d_096570c8");
class F0881db94 {
public:
    void trigger() __asm__("FUN_0881db94");
    int isInState(int s) __asm__("FUN_0881a738");
    void call1_0881a4d8(int s) __asm__("FUN_0881a4d8");
    void call1_0881a774(int s) __asm__("FUN_0881a774");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F0881db94::trigger()
{
    CHBTrace trace(&tr0881db94);
    trace.info(S(0x9656bdc), S(0x9656f80));
    if (m_state == 31) {
        hbAssertFailed(654, S(0x9656800));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96568dc), S(0x9656910), S(0x9656f80));
        hbErrorMsg(657, S(0x9656800), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                trace.info(S(0x9656860), S(0x965662c), S(0x965662c), S(0x9656618));
                (*(void (**)(char *))(*(char **)m_owner_32 + 172))(m_owner_32);
            } else if (isInState(9)) {
                trace.info(S(0x9656860), S(0x96565fc), S(0x96565fc), S(0x96565e8));
                (*(void (**)(char *))(*(char **)m_owner_32 + 172))(m_owner_32);
            } else if (isInState(7)) {
                trace.info(S(0x9656860), S(0x96565d0), S(0x96565d0), S(0x96565c0));
                (*(void (**)(char *))(*(char **)m_owner_32 + 172))(m_owner_32);
            } else if (isInState(4)) {
                trace.info(S(0x9656860), S(0x96565a0), S(0x9656618), S(0x9656570));
                call1_0881a774(4);
                (*(void (**)(char *))(*(char **)m_owner_32 + 28))(m_owner_32);
                call1_0881a4d8(10);
                m_act_40 = 10;
            } else if (isInState(12)) {
                trace.info(S(0x9656860), S(0x9656648), S(0x9656618), S(0x9656570));
                call1_0881a774(12);
                (*(void (**)(char *))(*(char **)m_owner_32 + 28))(m_owner_32);
                call1_0881a4d8(10);
                m_act_40 = 10;
            } else if (isInState(1)) {
                trace.info(S(0x9656860), S(0x9656570), S(0x9656570), S(0x9656564));
                (*(void (**)(char *))(*(char **)m_owner_32 + 24))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x965691c), names0881db94[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08973214 __asm__("d_09d05f88");
extern const char *const names08973214[] __asm__("d_096f1c2c");
class F08973214 {
public:
    void trigger() __asm__("FUN_08973214");
    int isInState(int s) __asm__("FUN_08972b3c");
    void call3_08973180(int p, int f, int t) __asm__("FUN_08973180");
    char m_pad0[48];
    int m_state;
    int m_inAction;
};
void F08973214::trigger()
{
    CHBTrace trace(&tr08973214);
    trace.info(S(0x96f1a64), S(0x96f1a80));
    if (m_state == 6) {
        hbAssertFailed(581, S(0x96f1944));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f19ac), S(0x96f19e0), S(0x96f1a90));
        hbErrorMsg(584, S(0x96f1944), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_08973180(2, 3, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f1a1c), names08973214[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr089746a8 __asm__("d_09d05fa4");
extern const char *const names089746a8[] __asm__("d_096f235c");
class F089746a8 {
public:
    void trigger() __asm__("FUN_089746a8");
    int isInState(int s) __asm__("FUN_08973bd8");
    void call3_08974290(int p, int f, int t) __asm__("FUN_08974290");
    char m_pad0[116];
    int m_state;
    int m_inAction;
};
void F089746a8::trigger()
{
    CHBTrace trace(&tr089746a8);
    trace.info(S(0x96f1fe4), S(0x96f2074));
    if (m_state == 23) {
        hbAssertFailed(1315, S(0x96f1ecc));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f1f2c), S(0x96f1f60), S(0x96f207c));
        hbErrorMsg(1318, S(0x96f1ecc), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                call3_08974290(0, 2, 12);
            } else if (isInState(13)) {
                call3_08974290(0, 13, 12);
            } else if (isInState(17)) {
                call3_08974290(0, 17, 12);
            } else if (isInState(7)) {
                call3_08974290(0, 7, 22);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f1f70), names089746a8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08975084 __asm__("d_09d05fa4");
extern const char *const names08975084[] __asm__("d_096f235c");
class F08975084 {
public:
    void trigger() __asm__("FUN_08975084");
    int isInState(int s) __asm__("FUN_08973bd8");
    void call1_08973c14(int s) __asm__("FUN_08973c14");
    void call1_089740e8(int s) __asm__("FUN_089740e8");
    char m_pad0[16];
    char *m_owner_16;
    int m_act_20;
    char m_pad1[92];
    int m_state;
    int m_inAction;
};
void F08975084::trigger()
{
    CHBTrace trace(&tr08975084);
    trace.info(S(0x96f1fe4), S(0x96f2100));
    if (m_state == 23) {
        hbAssertFailed(1540, S(0x96f1ecc));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f1f2c), S(0x96f1f60), S(0x96f2110));
        hbErrorMsg(1543, S(0x96f1ecc), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(12)) {
                trace.info(S(0x96f1fa8), S(0x96f1e10), S(0x96f1d50), S(0x96f1d40));
                call1_08973c14(12);
                (*(void (**)(char *))(*(char **)m_owner_16 + 84))(m_owner_16);
                call1_089740e8(1);
                m_act_20 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f1f70), names08975084[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr089751ec __asm__("d_09d05fa4");
extern const char *const names089751ec[] __asm__("d_096f235c");
class F089751ec {
public:
    void trigger() __asm__("FUN_089751ec");
    int isInState(int s) __asm__("FUN_08973bd8");
    void call1_08973c14(int s) __asm__("FUN_08973c14");
    void call1_089740e8(int s) __asm__("FUN_089740e8");
    char m_pad0[16];
    char *m_owner_16;
    int m_act_20;
    char m_pad1[92];
    int m_state;
    int m_inAction;
};
void F089751ec::trigger()
{
    CHBTrace trace(&tr089751ec);
    trace.info(S(0x96f1fe4), S(0x96f212c));
    if (m_state == 23) {
        hbAssertFailed(1258, S(0x96f1ecc));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f1f2c), S(0x96f1f60), S(0x96f2138));
        hbErrorMsg(1261, S(0x96f1ecc), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(7)) {
                trace.info(S(0x96f1fa8), S(0x96f1db8), S(0x96f1d50), S(0x96f1d40));
                call1_08973c14(7);
                (*(void (**)(char *))(*(char **)m_owner_16 + 88))(m_owner_16);
                call1_089740e8(1);
                m_act_20 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f1f70), names089751ec[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08975354 __asm__("d_09d05fa4");
extern const char *const names08975354[] __asm__("d_096f235c");
class F08975354 {
public:
    void trigger() __asm__("FUN_08975354");
    int isInState(int s) __asm__("FUN_08973bd8");
    void call1_08973c14(int s) __asm__("FUN_08973c14");
    void call1_089740e8(int s) __asm__("FUN_089740e8");
    char m_pad0[16];
    char *m_owner_16;
    int m_act_20;
    char m_pad1[92];
    int m_state;
    int m_inAction;
};
void F08975354::trigger()
{
    CHBTrace trace(&tr08975354);
    trace.info(S(0x96f1fe4), S(0x96f214c));
    if (m_state == 23) {
        hbAssertFailed(1161, S(0x96f1ecc));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f1f2c), S(0x96f1f60), S(0x96f2164));
        hbErrorMsg(1164, S(0x96f1ecc), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x96f1fa8), S(0x96f1d58), S(0x96f1d50), S(0x96f1d40));
                call1_08973c14(2);
                (*(void (**)(char *))(*(char **)m_owner_16 + 12))(m_owner_16);
                call1_089740e8(1);
                m_act_20 = 1;
            } else if (isInState(13)) {
                trace.info(S(0x96f1fa8), S(0x96f1e24), S(0x96f1d50), S(0x96f1d40));
                call1_08973c14(13);
                (*(void (**)(char *))(*(char **)m_owner_16 + 12))(m_owner_16);
                call1_089740e8(1);
                m_act_20 = 1;
            } else if (isInState(17)) {
                trace.info(S(0x96f1fa8), S(0x96f1e64), S(0x96f1d50), S(0x96f1d40));
                call1_08973c14(17);
                (*(void (**)(char *))(*(char **)m_owner_16 + 12))(m_owner_16);
                call1_089740e8(1);
                m_act_20 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f1f70), names08975354[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08976924 __asm__("d_09d05fc0");
extern const char *const names08976924[] __asm__("d_096f2fec");
class F08976924 {
public:
    void trigger() __asm__("FUN_08976924");
    char m_pad0[252];
    int m_state;
    int m_inAction;
};
void F08976924::trigger()
{
    CHBTrace trace(&tr08976924);
    trace.info(S(0x96f2968), S(0x96f2984));
    if (m_state == 53) {
        hbAssertFailed(1462, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2990));
        hbErrorMsg(1465, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(S(0x96f29e8), names08976924[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08977fe4 __asm__("d_09d05fc0");
extern const char *const names08977fe4[] __asm__("d_096f2fec");
class F08977fe4 {
public:
    void trigger() __asm__("FUN_08977fe4");
    int isInState(int s) __asm__("FUN_089764d8");
    void call3_08977014(int p, int f, int t) __asm__("FUN_08977014");
    char m_pad0[252];
    int m_state;
    int m_inAction;
};
void F08977fe4::trigger()
{
    CHBTrace trace(&tr08977fe4);
    trace.info(S(0x96f2968), S(0x96f2ca0));
    if (m_state == 53) {
        hbAssertFailed(1766, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2cb0));
        hbErrorMsg(1769, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(10)) {
                call3_08977014(8, 10, 17);
            } else if (isInState(19)) {
                call3_08977014(8, 19, 17);
            } else if (isInState(23)) {
                call3_08977014(8, 23, 17);
            } else if (isInState(28)) {
                call3_08977014(8, 28, 17);
            } else if (isInState(35)) {
                call3_08977014(8, 35, 17);
            } else if (isInState(39)) {
                call3_08977014(8, 39, 17);
            } else if (isInState(45)) {
                call3_08977014(8, 45, 17);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f29e8), names08977fe4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr089782d0 __asm__("d_09d05fc0");
extern const char *const names089782d0[] __asm__("d_096f2fec");
class F089782d0 {
public:
    void trigger() __asm__("FUN_089782d0");
    int isInState(int s) __asm__("FUN_089764d8");
    void call3_08977014(int p, int f, int t) __asm__("FUN_08977014");
    char m_pad0[252];
    int m_state;
    int m_inAction;
};
void F089782d0::trigger()
{
    CHBTrace trace(&tr089782d0);
    trace.info(S(0x96f2968), S(0x96f2cec));
    if (m_state == 53) {
        hbAssertFailed(1595, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2cf4));
        hbErrorMsg(1598, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                call3_08977014(0, 1, 3);
            } else if (isInState(52)) {
                call3_08977014(0, 52, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f29e8), names089782d0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08978db4 __asm__("d_09d05fc0");
extern const char *const names08978db4[] __asm__("d_096f2fec");
class F08978db4 {
public:
    void trigger() __asm__("FUN_08978db4");
    int isInState(int s) __asm__("FUN_089764d8");
    void call3_08977014(int p, int f, int t) __asm__("FUN_08977014");
    char m_pad0[252];
    int m_state;
    int m_inAction;
};
void F08978db4::trigger()
{
    CHBTrace trace(&tr08978db4);
    trace.info(S(0x96f2d6c), S(0x96f2de4));
    if (m_state == 53) {
        hbAssertFailed(831, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2de4));
        hbErrorMsg(834, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(41)) {
                call3_08977014(39, 41, 42);
            } else if (isInState(43)) {
                call3_08977014(39, 43, 40);
            } else if (isInState(29)) {
                call3_08977014(28, 29, 30);
            } else if (isInState(33)) {
                call3_08977014(28, 33, 34);
            } else if (isInState(24)) {
                call3_08977014(23, 24, 25);
            } else if (isInState(26)) {
                call3_08977014(23, 26, 27);
            } else if (isInState(21)) {
                call3_08977014(19, 21, 22);
            } else if (isInState(12)) {
                call3_08977014(10, 12, 14);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f29e8), names08978db4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08979550 __asm__("d_09d05fc0");
extern const char *const names08979550[] __asm__("d_096f2fec");
class F08979550 {
public:
    void trigger() __asm__("FUN_08979550");
    int isInState(int s) __asm__("FUN_089764d8");
    void call3_08977014(int p, int f, int t) __asm__("FUN_08977014");
    void call1_08976534(int s) __asm__("FUN_08976534");
    void call1_08976c9c(int s) __asm__("FUN_08976c9c");
    char m_pad0[32];
    char *m_owner_32;
    int m_act_36;
    char m_pad1[212];
    int m_state;
    int m_inAction;
};
void F08979550::trigger()
{
    CHBTrace trace(&tr08979550);
    trace.info(S(0x96f2968), S(0x96f2e5c));
    if (m_state == 53) {
        hbAssertFailed(1928, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2e68));
        hbErrorMsg(1931, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(S(0x96f2a4c), S(0x96f2570), S(0x96f2550), S(0x96f2544));
                call1_08976534(3);
                (*(void (**)(char *))(*(char **)m_owner_32 + 12))(m_owner_32);
                call1_08976c9c(1);
                m_act_36 = 1;
            } else if (isInState(52)) {
                call3_08977014(0, 52, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f29e8), names08979550[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr089799e8 __asm__("d_09d05fc0");
extern const char *const names089799e8[] __asm__("d_096f2fec");
class F089799e8 {
public:
    void trigger(int a1) __asm__("FUN_089799e8");
    int isInState(int s) __asm__("FUN_089764d8");
    void call1_08976534(int s) __asm__("FUN_08976534");
    void call1_08976c9c(int s) __asm__("FUN_08976c9c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[12];
    int m_act_48;
    char m_pad2[200];
    int m_state;
    int m_inAction;
};
void F089799e8::trigger(int a1)
{
    CHBTrace trace(&tr089799e8);
    trace.info(S(0x96f2d6c), S(0x96f2eac));
    if (m_state == 53) {
        hbAssertFailed(469, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2eac));
        hbErrorMsg(472, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(51)) {
                trace.info(S(0x96f2a4c), S(0x96f28ec), S(0x96f28ec), S(0x96f28d8));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 24))(m_owner_32, a1);
            } else if (isInState(8)) {
                trace.info(S(0x96f2a4c), S(0x96f25c4), S(0x96f25c4), S(0x96f2570));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 20))(m_owner_32, a1);
            } else if (isInState(7)) {
                trace.info(S(0x96f2a4c), S(0x96f25b4), S(0x96f28c4), S(0x96f2570));
                call1_08976534(7);
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 20))(m_owner_32, a1);
                call1_08976c9c(49);
                m_act_48 = 49;
            } else if (isInState(4)) {
                trace.info(S(0x96f2a4c), S(0x96f257c), S(0x96f257c), S(0x96f2570));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 20))(m_owner_32, a1);
            } else if (isInState(2)) {
                trace.info(S(0x96f2a4c), S(0x96f2560), S(0x96f2560), S(0x96f2550));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 24))(m_owner_32, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f29e8), names089799e8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08979c9c __asm__("d_09d05fc0");
extern const char *const names08979c9c[] __asm__("d_096f2fec");
class F08979c9c {
public:
    void trigger() __asm__("FUN_08979c9c");
    int isInState(int s) __asm__("FUN_089764d8");
    void call3_08977014(int p, int f, int t) __asm__("FUN_08977014");
    void call1_08976c64(int s) __asm__("FUN_08976c64");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[216];
    int m_state;
    int m_inAction;
};
void F08979c9c::trigger()
{
    CHBTrace trace(&tr08979c9c);
    trace.info(S(0x96f2968), S(0x96f2edc));
    if (m_state == 53) {
        hbAssertFailed(1654, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2ee8));
        hbErrorMsg(1657, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                call3_08977014(8, 9, 17);
            } else if (isInState(8)) {
                trace.info(S(0x96f2a4c), S(0x96f25c4), S(0x96f25c4), S(0x96f2570));
                (*(void (**)(char *))(*(char **)m_owner_32 + 40))(m_owner_32);
                call1_08976c64(7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f29e8), names08979c9c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08979fb4 __asm__("d_09d05fc0");
extern const char *const names08979fb4[] __asm__("d_096f2fec");
class F08979fb4 {
public:
    void trigger() __asm__("FUN_08979fb4");
    int isInState(int s) __asm__("FUN_089764d8");
    void call1_08976c64(int s) __asm__("FUN_08976c64");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[216];
    int m_state;
    int m_inAction;
};
void F08979fb4::trigger()
{
    CHBTrace trace(&tr08979fb4);
    trace.info(S(0x96f2d6c), S(0x96f2f4c));
    if (m_state == 53) {
        hbAssertFailed(586, S(0x96f2930));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x96f29a4), S(0x96f29d8), S(0x96f2f4c));
        hbErrorMsg(589, S(0x96f2930), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(8)) {
                trace.info(S(0x96f2a4c), S(0x96f25c4), S(0x96f25c4), S(0x96f2570));
                (*(void (**)(char *))(*(char **)m_owner_32 + 40))(m_owner_32);
                call1_08976c64(7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x96f29e8), names08979fb4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09218a5c __asm__("d_09d834ac");
extern const char *const names09218a5c[] __asm__("d_099e4328");
class F09218a5c {
public:
    void trigger() __asm__("FUN_09218a5c");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F09218a5c::trigger()
{
    CHBTrace trace(&tr09218a5c);
    trace.info(S(0x99e3e30), S(0x99e3e4c));
    if (m_state == 15) {
        hbAssertFailed(1123, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3e5c));
        hbErrorMsg(1126, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 14);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09218a5c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09218b88 __asm__("d_09d834ac");
extern const char *const names09218b88[] __asm__("d_099e4328");
class F09218b88 {
public:
    void trigger() __asm__("FUN_09218b88");
    int isInState(int s) __asm__("FUN_092184f0");
    void call1_09218384(int s) __asm__("FUN_09218384");
    void call1_0921852c(int s) __asm__("FUN_0921852c");
    char m_pad0[16];
    char *m_owner_16;
    int m_act_20;
    char m_pad1[60];
    int m_state;
    int m_inAction;
};
void F09218b88::trigger()
{
    CHBTrace trace(&tr09218b88);
    trace.info(S(0x99e3e30), S(0x99e3ed8));
    if (m_state == 15) {
        hbAssertFailed(1066, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3ee4));
        hbErrorMsg(1069, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e3e08), S(0x99e3c50), S(0x99e3c34), S(0x99e3c24));
                call1_0921852c(2);
                (*(void (**)(char *))(*(char **)m_owner_16 + 24))(m_owner_16);
                call1_09218384(1);
                m_act_20 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09218b88[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09218cf0 __asm__("d_09d834ac");
extern const char *const names09218cf0[] __asm__("d_099e4328");
class F09218cf0 {
public:
    void trigger() __asm__("FUN_09218cf0");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F09218cf0::trigger()
{
    CHBTrace trace(&tr09218cf0);
    trace.info(S(0x99e3e30), S(0x99e3efc));
    if (m_state == 15) {
        hbAssertFailed(1018, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3f10));
        hbErrorMsg(1021, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 13);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09218cf0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09218e1c __asm__("d_09d834ac");
extern const char *const names09218e1c[] __asm__("d_099e4328");
class F09218e1c {
public:
    void trigger() __asm__("FUN_09218e1c");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F09218e1c::trigger()
{
    CHBTrace trace(&tr09218e1c);
    trace.info(S(0x99e3e30), S(0x99e3f2c));
    if (m_state == 15) {
        hbAssertFailed(970, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3f38));
        hbErrorMsg(973, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 11);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09218e1c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09218f48 __asm__("d_09d834ac");
extern const char *const names09218f48[] __asm__("d_099e4328");
class F09218f48 {
public:
    void trigger() __asm__("FUN_09218f48");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F09218f48::trigger()
{
    CHBTrace trace(&tr09218f48);
    trace.info(S(0x99e3e30), S(0x99e3f50));
    if (m_state == 15) {
        hbAssertFailed(922, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3f58));
        hbErrorMsg(925, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09218f48[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09219074 __asm__("d_09d834ac");
extern const char *const names09219074[] __asm__("d_099e4328");
class F09219074 {
public:
    void trigger() __asm__("FUN_09219074");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F09219074::trigger()
{
    CHBTrace trace(&tr09219074);
    trace.info(S(0x99e3e30), S(0x99e3f6c));
    if (m_state == 15) {
        hbAssertFailed(874, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3f78));
        hbErrorMsg(877, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09219074[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092191a0 __asm__("d_09d834ac");
extern const char *const names092191a0[] __asm__("d_099e4328");
class F092191a0 {
public:
    void trigger() __asm__("FUN_092191a0");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F092191a0::trigger()
{
    CHBTrace trace(&tr092191a0);
    trace.info(S(0x99e3e30), S(0x99e3f8c));
    if (m_state == 15) {
        hbAssertFailed(826, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3f9c));
        hbErrorMsg(829, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names092191a0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092192cc __asm__("d_09d834ac");
extern const char *const names092192cc[] __asm__("d_099e4328");
class F092192cc {
public:
    void trigger() __asm__("FUN_092192cc");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F092192cc::trigger()
{
    CHBTrace trace(&tr092192cc);
    trace.info(S(0x99e3e30), S(0x99e3fb8));
    if (m_state == 15) {
        hbAssertFailed(778, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3fc8));
        hbErrorMsg(781, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names092192cc[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092193f8 __asm__("d_09d834ac");
extern const char *const names092193f8[] __asm__("d_099e4328");
class F092193f8 {
public:
    void trigger() __asm__("FUN_092193f8");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F092193f8::trigger()
{
    CHBTrace trace(&tr092193f8);
    trace.info(S(0x99e3e30), S(0x99e3fe4));
    if (m_state == 15) {
        hbAssertFailed(730, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e3ff4));
        hbErrorMsg(733, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 12);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names092193f8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09219524 __asm__("d_09d834ac");
extern const char *const names09219524[] __asm__("d_099e4328");
class F09219524 {
public:
    void trigger() __asm__("FUN_09219524");
    int isInState(int s) __asm__("FUN_092184f0");
    void call3_09218674(int p, int f, int t) __asm__("FUN_09218674");
    char m_pad0[84];
    int m_state;
    int m_inAction;
};
void F09219524::trigger()
{
    CHBTrace trace(&tr09219524);
    trace.info(S(0x99e3e30), S(0x99e4010));
    if (m_state == 15) {
        hbAssertFailed(682, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e4020));
        hbErrorMsg(685, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09218674(2, 3, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09219524[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09219914 __asm__("d_09d834ac");
extern const char *const names09219914[] __asm__("d_099e4328");
class F09219914 {
public:
    void trigger(int a1, int a2) __asm__("FUN_09219914");
    int isInState(int s) __asm__("FUN_092184f0");
    char m_pad0[16];
    char *m_owner_16;
    char m_pad1[64];
    int m_state;
    int m_inAction;
};
void F09219914::trigger(int a1, int a2)
{
    CHBTrace trace(&tr09219914);
    trace.info(S(0x99e403c), S(0x99e40b8));
    if (m_state == 15) {
        hbAssertFailed(526, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e40b8));
        hbErrorMsg(529, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e3e08), S(0x99e3c50), S(0x99e3c50), S(0x99e3c24));
                (*(void (**)(char *, int, int))(*(char **)m_owner_16 + 52))(m_owner_16, a1, a2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09219914[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09219bd8 __asm__("d_09d834ac");
extern const char *const names09219bd8[] __asm__("d_099e4328");
class F09219bd8 {
public:
    void trigger(int a1, int a2) __asm__("FUN_09219bd8");
    int isInState(int s) __asm__("FUN_092184f0");
    char m_pad0[16];
    char *m_owner_16;
    char m_pad1[64];
    int m_state;
    int m_inAction;
};
void F09219bd8::trigger(int a1, int a2)
{
    CHBTrace trace(&tr09219bd8);
    trace.info(S(0x99e403c), S(0x99e4158));
    if (m_state == 15) {
        hbAssertFailed(252, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e4158));
        hbErrorMsg(255, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e3e08), S(0x99e3c50), S(0x99e3c50), S(0x99e3c24));
                (*(void (**)(char *, int, int))(*(char **)m_owner_16 + 28))(m_owner_16, a1, a2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09219bd8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09219d28 __asm__("d_09d834ac");
extern const char *const names09219d28[] __asm__("d_099e4328");
class F09219d28 {
public:
    void trigger(int a1, int a2) __asm__("FUN_09219d28");
    int isInState(int s) __asm__("FUN_092184f0");
    void call1_09218384(int s) __asm__("FUN_09218384");
    void call1_0921852c(int s) __asm__("FUN_0921852c");
    char m_pad0[16];
    char *m_owner_16;
    int m_act_20;
    char m_pad1[60];
    int m_state;
    int m_inAction;
};
void F09219d28::trigger(int a1, int a2)
{
    CHBTrace trace(&tr09219d28);
    trace.info(S(0x99e403c), S(0x99e4188));
    if (m_state == 15) {
        hbAssertFailed(195, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e4188));
        hbErrorMsg(198, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e3e08), S(0x99e3c34), S(0x99e3c50), S(0x99e3c24));
                call1_0921852c(1);
                (*(void (**)(char *, int, int))(*(char **)m_owner_16 + 12))(m_owner_16, a1, a2);
                call1_09218384(2);
                m_act_20 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09219d28[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09219f78 __asm__("d_09d834ac");
extern const char *const names09219f78[] __asm__("d_099e4328");
class F09219f78 {
public:
    void trigger() __asm__("FUN_09219f78");
    int isInState(int s) __asm__("FUN_092184f0");
    void call1_09219f44(int s) __asm__("FUN_09219f44");
    char m_pad0[16];
    char *m_owner_16;
    char m_pad1[64];
    int m_state;
    int m_inAction;
};
void F09219f78::trigger()
{
    CHBTrace trace(&tr09219f78);
    trace.info(S(0x99e3e30), S(0x99e41b0));
    if (m_state == 15) {
        hbAssertFailed(1171, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e41cc));
        hbErrorMsg(1174, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e3e08), S(0x99e3c50), S(0x99e3c50), S(0x99e3c24));
                (*(void (**)(char *, const int &, const int &))(*(char **)m_owner_16 + 16))(m_owner_16, 2, 1);
                call1_09219f44(8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names09219f78[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921a1bc __asm__("d_09d834ac");
extern const char *const names0921a1bc[] __asm__("d_099e4328");
class F0921a1bc {
public:
    void trigger() __asm__("FUN_0921a1bc");
    int isInState(int s) __asm__("FUN_092184f0");
    void call1_09219f44(int s) __asm__("FUN_09219f44");
    char m_pad0[16];
    char *m_owner_16;
    char m_pad1[64];
    int m_state;
    int m_inAction;
};
void F0921a1bc::trigger()
{
    CHBTrace trace(&tr0921a1bc);
    trace.info(S(0x99e403c), S(0x99e4248));
    if (m_state == 15) {
        hbAssertFailed(421, S(0x99e3d98));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e3e74), S(0x99e3ea8), S(0x99e4248));
        hbErrorMsg(424, S(0x99e3d98), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e3e08), S(0x99e3c50), S(0x99e3c50), S(0x99e3c24));
                (*(void (**)(char *))(*(char **)m_owner_16 + 84))(m_owner_16);
                call1_09219f44(8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e3ebc), names0921a1bc[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b0dc __asm__("d_09d834c8");
extern const char *const names0921b0dc[] __asm__("d_099e4dd4");
class F0921b0dc {
public:
    void trigger() __asm__("FUN_0921b0dc");
    int isInState(int s) __asm__("FUN_0921aa78");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[72];
    int m_state;
    int m_inAction;
};
void F0921b0dc::trigger()
{
    CHBTrace trace(&tr0921b0dc);
    trace.info(S(0x99e4740), S(0x99e47f4));
    if (m_state == 17) {
        hbAssertFailed(1516, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e480c));
        hbErrorMsg(1519, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e44dc), S(0x99e44d0));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 76))(m_owner_32, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921b0dc[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b230 __asm__("d_09d834c8");
extern const char *const names0921b230[] __asm__("d_099e4dd4");
class F0921b230 {
public:
    void trigger() __asm__("FUN_0921b230");
    int isInState(int s) __asm__("FUN_0921aa78");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[72];
    int m_state;
    int m_inAction;
};
void F0921b230::trigger()
{
    CHBTrace trace(&tr0921b230);
    trace.info(S(0x99e4740), S(0x99e4830));
    if (m_state == 17) {
        hbAssertFailed(1464, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4844));
        hbErrorMsg(1467, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(10)) {
                trace.info(S(0x99e4718), S(0x99e45c8), S(0x99e45c8), S(0x99e4544));
                (*(void (**)(char *))(*(char **)m_owner_32 + 80))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921b230[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921b4a4 __asm__("d_09d834c8");
extern const char *const names0921b4a4[] __asm__("d_099e4dd4");
class F0921b4a4 {
public:
    void trigger() __asm__("FUN_0921b4a4");
    int isInState(int s) __asm__("FUN_0921aa78");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[72];
    int m_state;
    int m_inAction;
};
void F0921b4a4::trigger()
{
    CHBTrace trace(&tr0921b4a4);
    trace.info(S(0x99e4740), S(0x99e489c));
    if (m_state == 17) {
        hbAssertFailed(1364, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e48b0));
        hbErrorMsg(1367, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e44dc), S(0x99e44d0));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 76))(m_owner_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921b4a4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921baa4 __asm__("d_09d834c8");
extern const char *const names0921baa4[] __asm__("d_099e4dd4");
class F0921baa4 {
public:
    void trigger() __asm__("FUN_0921baa4");
    int isInState(int s) __asm__("FUN_0921aa78");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[72];
    int m_state;
    int m_inAction;
};
void F0921baa4::trigger()
{
    CHBTrace trace(&tr0921baa4);
    trace.info(S(0x99e497c), S(0x99e49cc));
    if (m_state == 17) {
        hbAssertFailed(835, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e49ec));
        hbErrorMsg(838, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(10)) {
                trace.info(S(0x99e4718), S(0x99e45c8), S(0x99e45c8), S(0x99e4544));
                (*(void (**)(char *))(*(char **)m_owner_32 + 80))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921baa4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921bee8 __asm__("d_09d834c8");
extern const char *const names0921bee8[] __asm__("d_099e4dd4");
class F0921bee8 {
public:
    void trigger(int a1) __asm__("FUN_0921bee8");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call1_0921a838(int s) __asm__("FUN_0921a838");
    void call1_0921aab4(int s) __asm__("FUN_0921aab4");
    char m_pad0[32];
    char *m_owner_32;
    int m_act_36;
    char m_pad1[68];
    int m_state;
    int m_inAction;
};
void F0921bee8::trigger(int a1)
{
    CHBTrace trace(&tr0921bee8);
    trace.info(S(0x99e4a90), S(0x99e4ac8));
    if (m_state == 17) {
        hbAssertFailed(629, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4ac8));
        hbErrorMsg(632, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e4688), S(0x99e44d0));
                call1_0921aab4(1);
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 96))(m_owner_32, a1);
                call1_0921a838(16);
                m_act_36 = 16;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921bee8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921c050 __asm__("d_09d834c8");
extern const char *const names0921c050[] __asm__("d_099e4dd4");
class F0921c050 {
public:
    void trigger(int a1, int a2) __asm__("FUN_0921c050");
    int isInState(int s) __asm__("FUN_0921aa78");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[72];
    int m_state;
    int m_inAction;
};
void F0921c050::trigger(int a1, int a2)
{
    CHBTrace trace(&tr0921c050);
    trace.info(S(0x99e4a90), S(0x99e4b1c));
    if (m_state == 17) {
        hbAssertFailed(540, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4b1c));
        hbErrorMsg(543, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e44dc), S(0x99e44d0));
                (*(void (**)(char *, int, int))(*(char **)m_owner_32 + 72))(m_owner_32, a1, a2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921c050[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921c1a4 __asm__("d_09d834c8");
extern const char *const names0921c1a4[] __asm__("d_099e4dd4");
class F0921c1a4 {
public:
    void trigger(int a1) __asm__("FUN_0921c1a4");
    int isInState(int s) __asm__("FUN_0921aa78");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[72];
    int m_state;
    int m_inAction;
};
void F0921c1a4::trigger(int a1)
{
    CHBTrace trace(&tr0921c1a4);
    trace.info(S(0x99e4a90), S(0x99e4b50));
    if (m_state == 17) {
        hbAssertFailed(488, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4b50));
        hbErrorMsg(491, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e44dc), S(0x99e44d0));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 68))(m_owner_32, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921c1a4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921c418 __asm__("d_09d834c8");
extern const char *const names0921c418[] __asm__("d_099e4dd4");
class F0921c418 {
public:
    void trigger(int a1) __asm__("FUN_0921c418");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call1_0921a838(int s) __asm__("FUN_0921a838");
    void call1_0921aab4(int s) __asm__("FUN_0921aab4");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[20];
    int m_act_56;
    char m_pad2[48];
    int m_state;
    int m_inAction;
};
void F0921c418::trigger(int a1)
{
    CHBTrace trace(&tr0921c418);
    trace.info(S(0x99e4a90), S(0x99e4b98));
    if (m_state == 17) {
        hbAssertFailed(294, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4b98));
        hbErrorMsg(297, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(10)) {
                trace.info(S(0x99e4718), S(0x99e45c8), S(0x99e45e8), S(0x99e4544));
                call1_0921aab4(10);
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 28))(m_owner_32, a1);
                call1_0921a838(11);
                m_act_56 = 11;
            } else if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e44dc), S(0x99e44d0));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 28))(m_owner_32, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921c418[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921c5b4 __asm__("d_09d834c8");
extern const char *const names0921c5b4[] __asm__("d_099e4dd4");
class F0921c5b4 {
public:
    void trigger() __asm__("FUN_0921c5b4");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call3_0921ac54(int p, int f, int t) __asm__("FUN_0921ac54");
    char m_pad0[108];
    int m_state;
    int m_inAction;
};
void F0921c5b4::trigger()
{
    CHBTrace trace(&tr0921c5b4);
    trace.info(S(0x99e4a90), S(0x99e4bcc));
    if (m_state == 17) {
        hbAssertFailed(235, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4bcc));
        hbErrorMsg(238, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                call3_0921ac54(3, 13, 4);
            } else if (isInState(2)) {
                call3_0921ac54(1, 2, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921c5b4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921c7dc __asm__("d_09d834c8");
extern const char *const names0921c7dc[] __asm__("d_099e4dd4");
class F0921c7dc {
public:
    void trigger() __asm__("FUN_0921c7dc");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call1_0921a838(int s) __asm__("FUN_0921a838");
    void call1_0921aab4(int s) __asm__("FUN_0921aab4");
    void call1_0921c7a4(int s) __asm__("FUN_0921c7a4");
    char m_pad0[48];
    int m_act_48;
    char m_pad1[56];
    int m_state;
    int m_inAction;
};
void F0921c7dc::trigger()
{
    CHBTrace trace(&tr0921c7dc);
    trace.info(S(0x99e4740), S(0x99e4be8));
    if (m_state == 17) {
        hbAssertFailed(1259, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4c04));
        hbErrorMsg(1262, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(14)) {
                trace.info(S(0x99e4718), S(0x99e4650), S(0x99e4630), S(0x99e4510));
                call1_0921aab4(14);
                call1_0921c7a4(7);
                call1_0921a838(13);
                m_act_48 = 13;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921c7dc[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921c944 __asm__("d_09d834c8");
extern const char *const names0921c944[] __asm__("d_099e4dd4");
class F0921c944 {
public:
    void trigger() __asm__("FUN_0921c944");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call3_0921ac54(int p, int f, int t) __asm__("FUN_0921ac54");
    void call1_0921a838(int s) __asm__("FUN_0921a838");
    void call1_0921aab4(int s) __asm__("FUN_0921aab4");
    void call1_0921c7a4(int s) __asm__("FUN_0921c7a4");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[20];
    int m_act_56;
    char m_pad2[48];
    int m_state;
    int m_inAction;
};
void F0921c944::trigger()
{
    CHBTrace trace(&tr0921c944);
    trace.info(S(0x99e4740), S(0x99e4c2c));
    if (m_state == 17) {
        hbAssertFailed(1109, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4c40));
        hbErrorMsg(1112, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(6)) {
                call3_0921ac54(5, 6, 7);
            } else if (isInState(8)) {
                call3_0921ac54(5, 8, 11);
            } else if (isInState(11)) {
                trace.info(S(0x99e4718), S(0x99e45e8), S(0x99e45a8), S(0x99e4544));
                call1_0921aab4(11);
                (*(void (**)(char *))(*(char **)m_owner_32 + 36))(m_owner_32);
                call1_0921c7a4(4);
                call1_0921a838(9);
                m_act_56 = 9;
            } else if (isInState(10)) {
                call3_0921ac54(5, 10, 11);
            } else if (isInState(7)) {
                call3_0921ac54(5, 7, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921c944[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921cb20 __asm__("d_09d834c8");
extern const char *const names0921cb20[] __asm__("d_099e4dd4");
class F0921cb20 {
public:
    void trigger() __asm__("FUN_0921cb20");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call3_0921ac54(int p, int f, int t) __asm__("FUN_0921ac54");
    void call1_0921a838(int s) __asm__("FUN_0921a838");
    void call1_0921aab4(int s) __asm__("FUN_0921aab4");
    void call1_0921c7a4(int s) __asm__("FUN_0921c7a4");
    char m_pad0[48];
    int m_act_48;
    char m_pad1[56];
    int m_state;
    int m_inAction;
};
void F0921cb20::trigger()
{
    CHBTrace trace(&tr0921cb20);
    trace.info(S(0x99e4740), S(0x99e4c60));
    if (m_state == 17) {
        hbAssertFailed(993, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4c74));
        hbErrorMsg(996, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                call3_0921ac54(3, 4, 15);
            } else if (isInState(15)) {
                trace.info(S(0x99e4718), S(0x99e466c), S(0x99e4544), S(0x99e4510));
                call1_0921aab4(15);
                call1_0921c7a4(3);
                call1_0921a838(5);
                m_act_48 = 5;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921cb20[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921cca8 __asm__("d_09d834c8");
extern const char *const names0921cca8[] __asm__("d_099e4dd4");
class F0921cca8 {
public:
    void trigger() __asm__("FUN_0921cca8");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call1_0921a838(int s) __asm__("FUN_0921a838");
    void call1_0921aab4(int s) __asm__("FUN_0921aab4");
    void call1_0921c7a4(int s) __asm__("FUN_0921c7a4");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[64];
    int m_state;
    int m_inAction;
};
void F0921cca8::trigger()
{
    CHBTrace trace(&tr0921cca8);
    trace.info(S(0x99e4740), S(0x99e4c90));
    if (m_state == 17) {
        hbAssertFailed(935, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4ca8));
        hbErrorMsg(938, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(S(0x99e4718), S(0x99e4510), S(0x99e44f4), S(0x99e44dc));
                call1_0921aab4(3);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 28))(m_owner_32, 13);
                call1_0921c7a4(7);
                call1_0921a838(2);
                m_act_40 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921cca8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921cf1c __asm__("d_09d834c8");
extern const char *const names0921cf1c[] __asm__("d_099e4dd4");
class F0921cf1c {
public:
    void trigger() __asm__("FUN_0921cf1c");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call1_0921c7a4(int s) __asm__("FUN_0921c7a4");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[72];
    int m_state;
    int m_inAction;
};
void F0921cf1c::trigger()
{
    CHBTrace trace(&tr0921cf1c);
    trace.info(S(0x99e4a90), S(0x99e4d1c));
    if (m_state == 17) {
        hbAssertFailed(734, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4d1c));
        hbErrorMsg(737, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e44dc), S(0x99e44d0));
                (*(void (**)(char *))(*(char **)m_owner_32 + 24))(m_owner_32);
                call1_0921c7a4(10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921cf1c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921d068 __asm__("d_09d834c8");
extern const char *const names0921d068[] __asm__("d_099e4dd4");
class F0921d068 {
public:
    void trigger() __asm__("FUN_0921d068");
    int isInState(int s) __asm__("FUN_0921aa78");
    void call1_0921a838(int s) __asm__("FUN_0921a838");
    void call1_0921aab4(int s) __asm__("FUN_0921aab4");
    void call1_0921c7a4(int s) __asm__("FUN_0921c7a4");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[64];
    int m_state;
    int m_inAction;
};
void F0921d068::trigger()
{
    CHBTrace trace(&tr0921d068);
    trace.info(S(0x99e4a90), S(0x99e4d34));
    if (m_state == 17) {
        hbAssertFailed(414, S(0x99e46b0));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e4794), S(0x99e47c8), S(0x99e4d34));
        hbErrorMsg(417, S(0x99e46b0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(S(0x99e4718), S(0x99e4510), S(0x99e44f4), S(0x99e44dc));
                call1_0921aab4(3);
                (*(void (**)(char *))(*(char **)m_owner_32 + 24))(m_owner_32);
                call1_0921c7a4(7);
                call1_0921a838(2);
                m_act_40 = 2;
            } else if (isInState(1)) {
                trace.info(S(0x99e4718), S(0x99e44dc), S(0x99e44dc), S(0x99e44d0));
                (*(void (**)(char *))(*(char **)m_owner_32 + 24))(m_owner_32);
                call1_0921c7a4(10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e47d8), names0921d068[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921da2c __asm__("d_09d834e4");
extern const char *const names0921da2c[] __asm__("d_099e5928");
class F0921da2c {
public:
    void trigger() __asm__("FUN_0921da2c");
    char m_pad0[164];
    int m_state;
    int m_inAction;
};
void F0921da2c::trigger()
{
    CHBTrace trace(&tr0921da2c);
    trace.info(S(0x99e528c), S(0x99e52a8));
    if (m_state == 31) {
        hbAssertFailed(1984, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e52b8));
        hbErrorMsg(1987, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(S(0x99e5324), names0921da2c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921db1c __asm__("d_09d834e4");
extern const char *const names0921db1c[] __asm__("d_099e5928");
class F0921db1c {
public:
    void trigger() __asm__("FUN_0921db1c");
    int isInState(int s) __asm__("FUN_0921d560");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[128];
    int m_state;
    int m_inAction;
};
void F0921db1c::trigger()
{
    CHBTrace trace(&tr0921db1c);
    trace.info(S(0x99e5340), S(0x99e5358));
    if (m_state == 31) {
        hbAssertFailed(1932, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5368));
        hbErrorMsg(1935, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e5380), S(0x99e4fb8), S(0x99e4fb8), S(0x99e4fa0));
                (*(void (**)(char *))(*(char **)m_owner_32 + 148))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921db1c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921dcb8 __asm__("d_09d834e4");
extern const char *const names0921dcb8[] __asm__("d_099e5928");
class F0921dcb8 {
public:
    void trigger() __asm__("FUN_0921dcb8");
    int isInState(int s) __asm__("FUN_0921d560");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[128];
    int m_state;
    int m_inAction;
};
void F0921dcb8::trigger()
{
    CHBTrace trace(&tr0921dcb8);
    trace.info(S(0x99e5400), S(0x99e5418));
    if (m_state == 31) {
        hbAssertFailed(1880, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5418));
        hbErrorMsg(1883, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(28)) {
                trace.info(S(0x99e5380), S(0x99e51f0), S(0x99e51f0), S(0x99e4fb8));
                (*(void (**)(char *))(*(char **)m_owner_32 + 164))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921dcb8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921e1cc __asm__("d_09d834e4");
extern const char *const names0921e1cc[] __asm__("d_099e5928");
class F0921e1cc {
public:
    void trigger() __asm__("FUN_0921e1cc");
    char m_pad0[164];
    int m_state;
    int m_inAction;
};
void F0921e1cc::trigger()
{
    CHBTrace trace(&tr0921e1cc);
    trace.info(S(0x99e5400), S(0x99e549c));
    if (m_state == 31) {
        hbAssertFailed(1166, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e549c));
        hbErrorMsg(1169, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(S(0x99e5324), names0921e1cc[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f0a0 __asm__("d_09d834e4");
extern const char *const names0921f0a0[] __asm__("d_099e5928");
class F0921f0a0 {
public:
    void trigger() __asm__("FUN_0921f0a0");
    int isInState(int s) __asm__("FUN_0921d560");
    void call3_0921e6ac(int p, int f, int t) __asm__("FUN_0921e6ac");
    char m_pad0[164];
    int m_state;
    int m_inAction;
};
void F0921f0a0::trigger()
{
    CHBTrace trace(&tr0921f0a0);
    trace.info(S(0x99e5400), S(0x99e55f4));
    if (m_state == 31) {
        hbAssertFailed(1799, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e55f4));
        hbErrorMsg(1802, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(23)) {
                call3_0921e6ac(1, 23, 27);
            } else if (isInState(24)) {
                call3_0921e6ac(1, 24, 27);
            } else if (isInState(3)) {
                call3_0921e6ac(1, 3, 27);
            } else if (isInState(28)) {
                call3_0921e6ac(1, 28, 27);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921f0a0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f6b4 __asm__("d_09d834e4");
extern const char *const names0921f6b4[] __asm__("d_099e5928");
class F0921f6b4 {
public:
    void trigger() __asm__("FUN_0921f6b4");
    int isInState(int s) __asm__("FUN_0921d560");
    void call3_0921e6ac(int p, int f, int t) __asm__("FUN_0921e6ac");
    char m_pad0[164];
    int m_state;
    int m_inAction;
};
void F0921f6b4::trigger()
{
    CHBTrace trace(&tr0921f6b4);
    trace.info(S(0x99e5400), S(0x99e5668));
    if (m_state == 31) {
        hbAssertFailed(266, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5668));
        hbErrorMsg(269, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(24)) {
                call3_0921e6ac(1, 24, 25);
            } else if (isInState(29)) {
                call3_0921e6ac(0, 29, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921f6b4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f7f8 __asm__("d_09d834e4");
extern const char *const names0921f7f8[] __asm__("d_099e5928");
class F0921f7f8 {
public:
    void trigger() __asm__("FUN_0921f7f8");
    int isInState(int s) __asm__("FUN_0921d560");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    int m_act_36;
    char m_pad1[124];
    int m_state;
    int m_inAction;
};
void F0921f7f8::trigger()
{
    CHBTrace trace(&tr0921f7f8);
    trace.info(S(0x99e528c), S(0x99e5674));
    if (m_state == 31) {
        hbAssertFailed(2755, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5684));
        hbErrorMsg(2758, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e5380), S(0x99e4fb8), S(0x99e520c), S(0x99e4fa0));
                call1_0921d5b8(1);
                (*(void (**)(char *))(*(char **)m_owner_32 + 48))(m_owner_32);
                call1_0921e39c(29);
                m_act_36 = 29;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921f7f8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921f95c __asm__("d_09d834e4");
extern const char *const names0921f95c[] __asm__("d_099e5928");
class F0921f95c {
public:
    void trigger() __asm__("FUN_0921f95c");
    int isInState(int s) __asm__("FUN_0921d560");
    void call3_0921e6ac(int p, int f, int t) __asm__("FUN_0921e6ac");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F0921f95c::trigger()
{
    CHBTrace trace(&tr0921f95c);
    trace.info(S(0x99e528c), S(0x99e569c));
    if (m_state == 31) {
        hbAssertFailed(2351, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e56a8));
        hbErrorMsg(2354, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(19)) {
                trace.info(S(0x99e5380), S(0x99e5120), S(0x99e5098), S(0x99e4fb8));
                call1_0921d5b8(19);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 120))(m_owner_32, 0);
                call1_0921e39c(12);
                m_act_40 = 12;
            } else if (isInState(24)) {
                call3_0921e6ac(1, 24, 25);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921f95c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921fdec __asm__("d_09d834e4");
extern const char *const names0921fdec[] __asm__("d_099e5928");
class F0921fdec {
public:
    void trigger() __asm__("FUN_0921fdec");
    int isInState(int s) __asm__("FUN_0921d560");
    void call3_0921e6ac(int p, int f, int t) __asm__("FUN_0921e6ac");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    int m_act_36;
    char m_pad1[124];
    int m_state;
    int m_inAction;
};
void F0921fdec::trigger()
{
    CHBTrace trace(&tr0921fdec);
    trace.info(S(0x99e528c), S(0x99e56dc));
    if (m_state == 31) {
        hbAssertFailed(2078, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e56ec));
        hbErrorMsg(2081, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e5380), S(0x99e4fb8), S(0x99e5220), S(0x99e4fa0));
                call1_0921d5b8(1);
                (*(void (**)(char *))(*(char **)m_owner_32 + 48))(m_owner_32);
                call1_0921e39c(30);
                m_act_36 = 30;
            } else if (isInState(30)) {
                call3_0921e6ac(0, 30, 29);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921fdec[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0921ff74 __asm__("d_09d834e4");
extern const char *const names0921ff74[] __asm__("d_099e5928");
class F0921ff74 {
public:
    void trigger() __asm__("FUN_0921ff74");
    int isInState(int s) __asm__("FUN_0921d560");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F0921ff74::trigger()
{
    CHBTrace trace(&tr0921ff74);
    trace.info(S(0x99e528c), S(0x99e5704));
    if (m_state == 31) {
        hbAssertFailed(2021, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5714));
        hbErrorMsg(2024, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(S(0x99e5380), S(0x99e4fd8), S(0x99e517c), S(0x99e4fb8));
                call1_0921d5b8(3);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 108))(m_owner_32, 1);
                call1_0921e39c(23);
                m_act_40 = 23;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names0921ff74[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09220590 __asm__("d_09d834e4");
extern const char *const names09220590[] __asm__("d_099e5928");
class F09220590 {
public:
    void trigger() __asm__("FUN_09220590");
    int isInState(int s) __asm__("FUN_0921d560");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F09220590::trigger()
{
    CHBTrace trace(&tr09220590);
    trace.info(S(0x99e5400), S(0x99e57cc));
    if (m_state == 31) {
        hbAssertFailed(923, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e57cc));
        hbErrorMsg(926, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e5380), S(0x99e4fcc), S(0x99e5028), S(0x99e4fb8));
                call1_0921d5b8(2);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 108))(m_owner_32, 1);
                call1_0921e39c(7);
                m_act_40 = 7;
            } else if (isInState(1)) {
                trace.info(S(0x99e5380), S(0x99e4fb8), S(0x99e4fb8), S(0x99e4fa0));
                (*(void (**)(char *))(*(char **)m_owner_32 + 88))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names09220590[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09220730 __asm__("d_09d834e4");
extern const char *const names09220730[] __asm__("d_099e5928");
class F09220730 {
public:
    void trigger(int a1) __asm__("FUN_09220730");
    int isInState(int s) __asm__("FUN_0921d560");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F09220730::trigger(int a1)
{
    CHBTrace trace(&tr09220730);
    trace.info(S(0x99e5400), S(0x99e57dc));
    if (m_state == 31) {
        hbAssertFailed(746, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e57dc));
        hbErrorMsg(749, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e5380), S(0x99e4fcc), S(0x99e5058), S(0x99e4fb8));
                call1_0921d5b8(2);
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 72))(m_owner_32, a1);
                call1_0921e39c(9);
                m_act_40 = 9;
            } else if (isInState(17)) {
                trace.info(S(0x99e5380), S(0x99e50f4), S(0x99e50f4), S(0x99e4fb8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 120))(m_owner_32, 1);
            } else if (isInState(4)) {
                trace.info(S(0x99e5380), S(0x99e4ff0), S(0x99e4ff0), S(0x99e4fb8));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 124))(m_owner_32, a1);
            } else if (isInState(6)) {
                trace.info(S(0x99e5380), S(0x99e5018), S(0x99e5018), S(0x99e4fb8));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 124))(m_owner_32, a1);
            } else if (isInState(11)) {
                trace.info(S(0x99e5380), S(0x99e5084), S(0x99e5084), S(0x99e4fb8));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 124))(m_owner_32, a1);
            } else if (isInState(5)) {
                trace.info(S(0x99e5380), S(0x99e5004), S(0x99e5004), S(0x99e4fb8));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 124))(m_owner_32, a1);
            } else if (isInState(9)) {
                trace.info(S(0x99e5380), S(0x99e5058), S(0x99e5058), S(0x99e4fb8));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 124))(m_owner_32, a1);
            } else if (isInState(10)) {
                trace.info(S(0x99e5380), S(0x99e506c), S(0x99e506c), S(0x99e4fb8));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 124))(m_owner_32, a1);
            } else if (isInState(12)) {
                trace.info(S(0x99e5380), S(0x99e5098), S(0x99e5098), S(0x99e4fb8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 120))(m_owner_32, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names09220730[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09220a38 __asm__("d_09d834e4");
extern const char *const names09220a38[] __asm__("d_099e5928");
class F09220a38 {
public:
    void trigger() __asm__("FUN_09220a38");
    int isInState(int s) __asm__("FUN_0921d560");
    void call3_0921e6ac(int p, int f, int t) __asm__("FUN_0921e6ac");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[48];
    int m_act_84;
    char m_pad2[76];
    int m_state;
    int m_inAction;
};
void F09220a38::trigger()
{
    CHBTrace trace(&tr09220a38);
    trace.info(S(0x99e5400), S(0x99e57f4));
    if (m_state == 31) {
        hbAssertFailed(608, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e57f4));
        hbErrorMsg(611, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                call3_0921e6ac(12, 13, 14);
            } else if (isInState(15)) {
                trace.info(S(0x99e5380), S(0x99e50d4), S(0x99e50e0), S(0x99e5098));
                call1_0921d5b8(15);
                (*(void (**)(char *))(*(char **)m_owner_32 + 160))(m_owner_32);
                call1_0921e39c(16);
                m_act_84 = 16;
            } else if (isInState(4)) {
                call3_0921e6ac(1, 4, 6);
            } else if (isInState(9)) {
                call3_0921e6ac(1, 9, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names09220a38[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09220bf0 __asm__("d_09d834e4");
extern const char *const names09220bf0[] __asm__("d_099e5928");
class F09220bf0 {
public:
    void trigger() __asm__("FUN_09220bf0");
    int isInState(int s) __asm__("FUN_0921d560");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F09220bf0::trigger()
{
    CHBTrace trace(&tr09220bf0);
    trace.info(S(0x99e5400), S(0x99e5808));
    if (m_state == 31) {
        hbAssertFailed(536, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5808));
        hbErrorMsg(539, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(S(0x99e5380), S(0x99e4ff0), S(0x99e4fcc), S(0x99e4fb8));
                call1_0921d5b8(4);
                (*(void (**)(char *))(*(char **)m_owner_32 + 56))(m_owner_32);
                call1_0921e39c(2);
                m_act_40 = 2;
            } else if (isInState(1)) {
                trace.info(S(0x99e5380), S(0x99e4fb8), S(0x99e4fb8), S(0x99e4fa0));
                (*(void (**)(char *))(*(char **)m_owner_32 + 84))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names09220bf0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09220d84 __asm__("d_09d834e4");
extern const char *const names09220d84[] __asm__("d_099e5928");
class F09220d84 {
public:
    void trigger() __asm__("FUN_09220d84");
    int isInState(int s) __asm__("FUN_0921d560");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    int m_act_36;
    char m_pad1[124];
    int m_state;
    int m_inAction;
};
void F09220d84::trigger()
{
    CHBTrace trace(&tr09220d84);
    trace.info(S(0x99e5400), S(0x99e5824));
    if (m_state == 31) {
        hbAssertFailed(404, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5824));
        hbErrorMsg(407, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(6)) {
                trace.info(S(0x99e5380), S(0x99e5018), S(0x99e5018), S(0x99e4fb8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 68))(m_owner_32, 1);
            } else if (isInState(5)) {
                trace.info(S(0x99e5380), S(0x99e5004), S(0x99e5004), S(0x99e4fb8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 68))(m_owner_32, 1);
            } else if (isInState(10)) {
                trace.info(S(0x99e5380), S(0x99e506c), S(0x99e506c), S(0x99e4fb8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 68))(m_owner_32, 1);
            } else if (isInState(11)) {
                trace.info(S(0x99e5380), S(0x99e5084), S(0x99e5084), S(0x99e4fb8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 68))(m_owner_32, 1);
            } else if (isInState(17)) {
                trace.info(S(0x99e5380), S(0x99e50f4), S(0x99e50f4), S(0x99e4fb8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 68))(m_owner_32, 1);
            } else if (isInState(1)) {
                trace.info(S(0x99e5380), S(0x99e4fb8), S(0x99e520c), S(0x99e4fa0));
                call1_0921d5b8(1);
                (*(void (**)(char *))(*(char **)m_owner_32 + 48))(m_owner_32);
                call1_0921e39c(29);
                m_act_36 = 29;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names09220d84[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09221004 __asm__("d_09d834e4");
extern const char *const names09221004[] __asm__("d_099e5928");
class F09221004 {
public:
    void trigger() __asm__("FUN_09221004");
    int isInState(int s) __asm__("FUN_0921d560");
    void call3_0921e6ac(int p, int f, int t) __asm__("FUN_0921e6ac");
    void call1_0921d5b8(int s) __asm__("FUN_0921d5b8");
    void call1_0921e39c(int s) __asm__("FUN_0921e39c");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[120];
    int m_state;
    int m_inAction;
};
void F09221004::trigger()
{
    CHBTrace trace(&tr09221004);
    trace.info(S(0x99e5400), S(0x99e5834));
    if (m_state == 31) {
        hbAssertFailed(325, S(0x99e5248));
    } else if (m_inAction) {
        CHBFormatString msg(S(0x99e52d4), S(0x99e5308), S(0x99e5834));
        hbErrorMsg(328, S(0x99e5248), msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(19)) {
                trace.info(S(0x99e5380), S(0x99e5120), S(0x99e5098), S(0x99e4fb8));
                call1_0921d5b8(19);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 120))(m_owner_32, 0);
                call1_0921e39c(12);
                m_act_40 = 12;
            } else if (isInState(24)) {
                call3_0921e6ac(1, 24, 25);
            } else if (isInState(29)) {
                call3_0921e6ac(0, 29, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e5324), names09221004[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222444 __asm__("d_09d83500");
extern const char *const names09222444[] __asm__("d_099e7044");
class F09222444 {
public:
    void trigger() __asm__("FUN_09222444");
    int isInState(int s) __asm__("FUN_09221acc");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[216];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09222444::trigger()
{
    CHBTrace trace(&tr09222444);
    trace.info(S(0x99e615c), S(0x99e6204));
    if (m_sub.m_state == 59) {
        hbAssertFailed(4597, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6224));
        hbErrorMsg(4600, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(S(0x99e6250), S(0x99e5bc8), S(0x99e5bc8), S(0x99e5bb4));
                (*(void (**)(char *))(*(char **)m_owner_32 + 168))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09222444[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222688 __asm__("d_09d83500");
extern const char *const names09222688[] __asm__("d_099e7044");
class F09222688 {
public:
    void trigger() __asm__("FUN_09222688");
    int isInState(int s) __asm__("FUN_09221acc");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[216];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09222688::trigger()
{
    CHBTrace trace(&tr09222688);
    trace.info(S(0x99e615c), S(0x99e62b0));
    if (m_sub.m_state == 59) {
        hbAssertFailed(4069, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e62c4));
        hbErrorMsg(4072, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(8)) {
                trace.info(S(0x99e6250), S(0x99e5c44), S(0x99e5c44), S(0x99e5c14));
                (*(void (**)(char *))(*(char **)m_owner_32 + 56))(m_owner_32);
            } else if (isInState(23)) {
                trace.info(S(0x99e6250), S(0x99e5dac), S(0x99e5dac), S(0x99e5c14));
                (*(void (**)(char *))(*(char **)m_owner_32 + 56))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09222688[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092230d8 __asm__("d_09d83500");
extern const char *const names092230d8[] __asm__("d_099e7044");
class F092230d8 {
public:
    void trigger() __asm__("FUN_092230d8");
    int isInState(int s) __asm__("FUN_09221acc");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[216];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F092230d8::trigger()
{
    CHBTrace trace(&tr092230d8);
    trace.info(S(0x99e6480), S(0x99e6498));
    if (m_sub.m_state == 59) {
        hbAssertFailed(3073, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e64b4));
        hbErrorMsg(3076, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(16)) {
                trace.info(S(0x99e6250), S(0x99e5d08), S(0x99e5d08), S(0x99e5cbc));
                (*(void (**)(char *))(*(char **)m_owner_32 + 176))(m_owner_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names092230d8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09223370 __asm__("d_09d83500");
extern const char *const names09223370[] __asm__("d_099e7044");
class F09223370 {
public:
    void trigger() __asm__("FUN_09223370");
    int isInState(int s) __asm__("FUN_09221acc");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[216];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09223370::trigger()
{
    CHBTrace trace(&tr09223370);
    trace.info(S(0x99e6480), S(0x99e6508));
    if (m_sub.m_state == 59) {
        hbAssertFailed(2802, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6528));
        hbErrorMsg(2805, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(28)) {
                trace.info(S(0x99e6250), S(0x99e5e28), S(0x99e5e28), S(0x99e5bc8));
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 148))(m_owner_32, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09223370[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092234c4 __asm__("d_09d83500");
extern const char *const names092234c4[] __asm__("d_099e7044");
class F092234c4 {
public:
    void trigger(int a1) __asm__("FUN_092234c4");
    int isInState(int s) __asm__("FUN_09221acc");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[216];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F092234c4::trigger(int a1)
{
    CHBTrace trace(&tr092234c4);
    trace.info(S(0x99e6550), S(0x99e6568));
    if (m_sub.m_state == 59) {
        hbAssertFailed(2558, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6568));
        hbErrorMsg(2561, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(S(0x99e6250), S(0x99e5b98), S(0x99e5b98), S(0x99e5b8c));
                (*(void (**)(char *, int))(*(char **)m_owner_32 + 180))(m_owner_32, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names092234c4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09223eb0 __asm__("d_09d83500");
extern const char *const names09223eb0[] __asm__("d_099e7044");
class F09223eb0 {
public:
    void trigger() __asm__("FUN_09223eb0");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09223eb0::trigger()
{
    CHBTrace trace(&tr09223eb0);
    trace.info(S(0x99e615c), S(0x99e6640));
    if (m_sub.m_state == 59) {
        hbAssertFailed(4863, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6654));
        hbErrorMsg(4866, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(32)) {
                call3_09223cf0(31, 32, 34);
            } else if (isInState(32)) {
                call3_09223cf0(31, 32, 36);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09223eb0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224250 __asm__("d_09d83500");
extern const char *const names09224250[] __asm__("d_099e7044");
class F09224250 {
public:
    void trigger() __asm__("FUN_09224250");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09224250::trigger()
{
    CHBTrace trace(&tr09224250);
    trace.info(S(0x99e615c), S(0x99e66a4));
    if (m_sub.m_state == 59) {
        hbAssertFailed(4649, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e66bc));
        hbErrorMsg(4652, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(49)) {
                call3_09223cf0(2, 49, 42);
            } else if (isInState(50)) {
                call3_09223cf0(2, 50, 41);
            } else if (isInState(51)) {
                call3_09223cf0(2, 51, 44);
            } else if (isInState(53)) {
                call3_09223cf0(2, 53, 52);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09224250[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224ad0 __asm__("d_09d83500");
extern const char *const names09224ad0[] __asm__("d_099e7044");
class F09224ad0 {
public:
    void trigger() __asm__("FUN_09224ad0");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09224ad0::trigger()
{
    CHBTrace trace(&tr09224ad0);
    trace.info(S(0x99e615c), S(0x99e6818));
    if (m_sub.m_state == 59) {
        hbAssertFailed(3831, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6824));
        hbErrorMsg(3834, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(19)) {
                call3_09223cf0(13, 19, 20);
            } else if (isInState(15)) {
                call3_09223cf0(13, 15, 20);
            } else if (isInState(20)) {
                call3_09223cf0(13, 20, 16);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09224ad0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224e88 __asm__("d_09d83500");
extern const char *const names09224e88[] __asm__("d_099e7044");
class F09224e88 {
public:
    void trigger() __asm__("FUN_09224e88");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09224e88::trigger()
{
    CHBTrace trace(&tr09224e88);
    trace.info(S(0x99e615c), S(0x99e6890));
    if (m_sub.m_state == 59) {
        hbAssertFailed(3554, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e68a0));
        hbErrorMsg(3557, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(55)) {
                call3_09223cf0(1, 55, 54);
            } else if (isInState(56)) {
                call3_09223cf0(1, 56, 54);
            } else if (isInState(2)) {
                call3_09223cf0(1, 2, 54);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09224e88[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225498 __asm__("d_09d83500");
extern const char *const names09225498[] __asm__("d_099e7044");
class F09225498 {
public:
    void trigger() __asm__("FUN_09225498");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09225498::trigger()
{
    CHBTrace trace(&tr09225498);
    trace.info(S(0x99e6480), S(0x99e697c));
    if (m_sub.m_state == 59) {
        hbAssertFailed(2966, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6994));
        hbErrorMsg(2969, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(24)) {
                call3_09223cf0(6, 24, 9);
            } else if (isInState(23)) {
                call3_09223cf0(6, 23, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09225498[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092255e0 __asm__("d_09d83500");
extern const char *const names092255e0[] __asm__("d_099e7044");
class F092255e0 {
public:
    void trigger() __asm__("FUN_092255e0");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F092255e0::trigger()
{
    CHBTrace trace(&tr092255e0);
    trace.info(S(0x99e6480), S(0x99e69b4));
    if (m_sub.m_state == 59) {
        hbAssertFailed(2907, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e69c4));
        hbErrorMsg(2910, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                call3_09223cf0(2, 3, 40);
            } else if (isInState(45)) {
                call3_09223cf0(2, 45, 40);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names092255e0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226074 __asm__("d_09d83500");
extern const char *const names09226074[] __asm__("d_099e7044");
class F09226074 {
public:
    void trigger() __asm__("FUN_09226074");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09226074::trigger()
{
    CHBTrace trace(&tr09226074);
    trace.info(S(0x99e6550), S(0x99e6b30));
    if (m_sub.m_state == 59) {
        hbAssertFailed(2069, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6b30));
        hbErrorMsg(2072, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(40)) {
                call3_09223cf0(2, 40, 3);
            } else if (isInState(41)) {
                call3_09223cf0(2, 41, 3);
            } else if (isInState(43)) {
                call3_09223cf0(2, 43, 3);
            } else if (isInState(44)) {
                call3_09223cf0(2, 44, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09226074[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226b04 __asm__("d_09d83500");
extern const char *const names09226b04[] __asm__("d_099e7044");
class F09226b04 {
public:
    void trigger() __asm__("FUN_09226b04");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09226b04::trigger()
{
    CHBTrace trace(&tr09226b04);
    trace.info(S(0x99e6550), S(0x99e6c20));
    if (m_sub.m_state == 59) {
        hbAssertFailed(869, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6c20));
        hbErrorMsg(872, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(18)) {
                trace.info(S(0x99e6250), S(0x99e5d30), S(0x99e5d30), S(0x99e5d08));
            } else if (isInState(3)) {
                call3_09223cf0(2, 3, 40);
            } else if (isInState(39)) {
                call3_09223cf0(2, 39, 40);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09226b04[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226c74 __asm__("d_09d83500");
extern const char *const names09226c74[] __asm__("d_099e7044");
class F09226c74 {
public:
    void trigger() __asm__("FUN_09226c74");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    char m_pad0[252];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09226c74::trigger()
{
    CHBTrace trace(&tr09226c74);
    trace.info(S(0x99e6550), S(0x99e6c5c));
    if (m_sub.m_state == 59) {
        hbAssertFailed(714, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6c5c));
        hbErrorMsg(717, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                call3_09223cf0(1, 2, 54);
            } else if (isInState(55)) {
                call3_09223cf0(1, 55, 54);
            } else if (isInState(56)) {
                call3_09223cf0(1, 56, 54);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09226c74[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226dd0 __asm__("d_09d83500");
extern const char *const names09226dd0[] __asm__("d_099e7044");
class F09226dd0 {
public:
    void trigger() __asm__("FUN_09226dd0");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[180];
    int m_act_216;
    char m_pad2[32];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09226dd0::trigger()
{
    CHBTrace trace(&tr09226dd0);
    trace.info(S(0x99e615c), S(0x99e6c94));
    if (m_sub.m_state == 59) {
        hbAssertFailed(4492, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6ca4));
        hbErrorMsg(4495, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(46)) {
                trace.info(S(0x99e6250), S(0x99e5fd4), S(0x99e6008), S(0x99e5fb8));
                call1_09221b08(46);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 148))(m_owner_32, 1);
                call1_09223840(48);
                m_act_216 = 48;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09226dd0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226f48 __asm__("d_09d83500");
extern const char *const names09226f48[] __asm__("d_099e7044");
class F09226f48 {
public:
    void trigger() __asm__("FUN_09226f48");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[8];
    int m_act_44;
    char m_pad2[204];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09226f48::trigger()
{
    CHBTrace trace(&tr09226f48);
    trace.info(S(0x99e6550), S(0x99e6cbc));
    if (m_sub.m_state == 59) {
        hbAssertFailed(2352, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6cbc));
        hbErrorMsg(2355, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                trace.info(S(0x99e6250), S(0x99e5bc8), S(0x99e5fb8), S(0x99e5bb4));
                call1_09221b08(3);
                (*(void (**)(char *))(*(char **)m_owner_32 + 112))(m_owner_32);
                call1_09223840(45);
                m_act_44 = 45;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09226f48[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092270ac __asm__("d_09d83500");
extern const char *const names092270ac[] __asm__("d_099e7044");
class F092270ac {
public:
    void trigger() __asm__("FUN_092270ac");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[48];
    int m_act_48;
    char m_pad1[200];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F092270ac::trigger()
{
    CHBTrace trace(&tr092270ac);
    trace.info(S(0x99e6550), S(0x99e6ce0));
    if (m_sub.m_state == 59) {
        hbAssertFailed(1976, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6ce0));
        hbErrorMsg(1979, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(29)) {
                trace.info(S(0x99e6250), S(0x99e5e44), S(0x99e5be4), S(0x99e5bc8));
                call1_09221b08(29);
                call1_09223840(4);
                m_act_48 = 4;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names092270ac[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09227204 __asm__("d_09d83500");
extern const char *const names09227204[] __asm__("d_099e7044");
class F09227204 {
public:
    void trigger() __asm__("FUN_09227204");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[64];
    int m_act_100;
    char m_pad2[148];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09227204::trigger()
{
    CHBTrace trace(&tr09227204);
    trace.info(S(0x99e6550), S(0x99e6d00));
    if (m_sub.m_state == 59) {
        hbAssertFailed(1871, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6d00));
        hbErrorMsg(1874, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(18)) {
                trace.info(S(0x99e6250), S(0x99e5d30), S(0x99e5d18), S(0x99e5d08));
                call1_09221b08(18);
                (*(void (**)(char *))(*(char **)m_owner_32 + 16))(m_owner_32);
                call1_09223840(17);
                m_act_100 = 17;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09227204[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09227368 __asm__("d_09d83500");
extern const char *const names09227368[] __asm__("d_099e7044");
class F09227368 {
public:
    void trigger() __asm__("FUN_09227368");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[12];
    int m_act_48;
    char m_pad2[200];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09227368::trigger()
{
    CHBTrace trace(&tr09227368);
    trace.info(S(0x99e6550), S(0x99e6d20));
    if (m_sub.m_state == 59) {
        hbAssertFailed(1800, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6d20));
        hbErrorMsg(1803, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(S(0x99e6250), S(0x99e5be4), S(0x99e5e68), S(0x99e5bc8));
                call1_09221b08(4);
                (*(void (**)(char *))(*(char **)m_owner_32 + 72))(m_owner_32);
                call1_09223840(30);
                m_act_48 = 30;
            } else if (isInState(45)) {
                trace.info(S(0x99e6250), S(0x99e5fb8), S(0x99e5fb8), S(0x99e5bb4));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09227368[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09227744 __asm__("d_09d83500");
extern const char *const names09227744[] __asm__("d_099e7044");
class F09227744 {
public:
    void trigger() __asm__("FUN_09227744");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[4];
    int m_act_40;
    char m_pad2[208];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09227744::trigger()
{
    CHBTrace trace(&tr09227744);
    trace.info(S(0x99e6550), S(0x99e6d50));
    if (m_sub.m_state == 59) {
        hbAssertFailed(942, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6d50));
        hbErrorMsg(945, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                trace.info(S(0x99e6250), S(0x99e5bb4), S(0x99e60d8), S(0x99e5b98));
                call1_09221b08(2);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 148))(m_owner_32, 0);
                call1_09223840(56);
                m_act_40 = 56;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09227744[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09227bf0 __asm__("d_09d83500");
extern const char *const names09227bf0[] __asm__("d_099e7044");
class F09227bf0 {
public:
    void trigger() __asm__("FUN_09227bf0");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[84];
    int m_act_84;
    char m_pad1[164];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09227bf0::trigger()
{
    CHBTrace trace(&tr09227bf0);
    trace.info(S(0x99e615c), S(0x99e6db4));
    if (m_sub.m_state == 59) {
        hbAssertFailed(4221, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6dc8));
        hbErrorMsg(4224, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(21)) {
                call3_09223cf0(12, 21, 13);
            } else if (isInState(13)) {
                trace.info(S(0x99e6250), S(0x99e5cbc), S(0x99e5d74), S(0x99e5ca8));
                call1_09221b08(13);
                call1_09223808(20);
                call1_09223840(21);
                m_act_84 = 21;
            } else if (isInState(11)) {
                call3_09223cf0(10, 11, 12);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09227bf0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09227d94 __asm__("d_09d83500");
extern const char *const names09227d94[] __asm__("d_099e7044");
class F09227d94 {
public:
    void trigger() __asm__("FUN_09227d94");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[60];
    int m_act_60;
    char m_pad1[188];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09227d94::trigger()
{
    CHBTrace trace(&tr09227d94);
    trace.info(S(0x99e615c), S(0x99e6de8));
    if (m_sub.m_state == 59) {
        hbAssertFailed(3901, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6e00));
        hbErrorMsg(3904, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(7)) {
                trace.info(S(0x99e6250), S(0x99e5c2c), S(0x99e5dac), S(0x99e5c14));
                call1_09221b08(7);
                call1_09223808(17);
                call1_09223840(23);
                m_act_60 = 23;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09227d94[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09227efc __asm__("d_09d83500");
extern const char *const names09227efc[] __asm__("d_099e7044");
class F09227efc {
public:
    void trigger() __asm__("FUN_09227efc");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[60];
    int m_act_60;
    char m_pad1[188];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09227efc::trigger()
{
    CHBTrace trace(&tr09227efc);
    trace.info(S(0x99e615c), S(0x99e6e20));
    if (m_sub.m_state == 59) {
        hbAssertFailed(3412, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6e30));
        hbErrorMsg(3415, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(7)) {
                trace.info(S(0x99e6250), S(0x99e5c2c), S(0x99e5c44), S(0x99e5c14));
                call1_09221b08(7);
                call1_09223808(17);
                call1_09223840(8);
                m_act_60 = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09227efc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092282cc __asm__("d_09d83500");
extern const char *const names092282cc[] __asm__("d_099e7044");
class F092282cc {
public:
    void trigger() __asm__("FUN_092282cc");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[44];
    int m_act_44;
    char m_pad1[204];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F092282cc::trigger()
{
    CHBTrace trace(&tr092282cc);
    trace.info(S(0x99e6480), S(0x99e6ea0));
    if (m_sub.m_state == 59) {
        hbAssertFailed(3173, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6eb8));
        hbErrorMsg(3176, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(42)) {
                trace.info(S(0x99e6250), S(0x99e5f68), S(0x99e6024), S(0x99e5bb4));
                call1_09221b08(42);
                call1_09223808(28);
                call1_09223840(49);
                m_act_44 = 49;
            } else if (isInState(41)) {
                trace.info(S(0x99e6250), S(0x99e5f50), S(0x99e6040), S(0x99e5bb4));
                call1_09221b08(41);
                call1_09223808(28);
                call1_09223840(50);
                m_act_44 = 50;
            } else if (isInState(44)) {
                trace.info(S(0x99e6250), S(0x99e5fa0), S(0x99e605c), S(0x99e5bb4));
                call1_09221b08(44);
                call1_09223808(28);
                call1_09223840(51);
                m_act_44 = 51;
            } else if (isInState(52)) {
                trace.info(S(0x99e6250), S(0x99e607c), S(0x99e6094), S(0x99e5bb4));
                call1_09221b08(52);
                call1_09223808(28);
                call1_09223840(53);
                m_act_44 = 53;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names092282cc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092286d8 __asm__("d_09d83500");
extern const char *const names092286d8[] __asm__("d_099e7044");
class F092286d8 {
public:
    void trigger() __asm__("FUN_092286d8");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[16];
    int m_act_52;
    char m_pad2[196];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F092286d8::trigger()
{
    CHBTrace trace(&tr092286d8);
    trace.info(S(0x99e6550), S(0x99e6f24));
    if (m_sub.m_state == 59) {
        hbAssertFailed(2150, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6f24));
        hbErrorMsg(2153, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(6)) {
                trace.info(S(0x99e6250), S(0x99e5c14), S(0x99e5bf4), S(0x99e5be4));
                call1_09221b08(6);
                (*(void (**)(char *))(*(char **)m_owner_32 + 168))(m_owner_32);
                call1_09223808(2);
                call1_09223840(5);
                m_act_52 = 5;
            } else if (isInState(5)) {
                call3_09223cf0(4, 5, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names092286d8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09228868 __asm__("d_09d83500");
extern const char *const names09228868[] __asm__("d_099e7044");
class F09228868 {
public:
    void trigger() __asm__("FUN_09228868");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[76];
    int m_act_76;
    char m_pad1[172];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09228868::trigger()
{
    CHBTrace trace(&tr09228868);
    trace.info(S(0x99e6550), S(0x99e6f44));
    if (m_sub.m_state == 59) {
        hbAssertFailed(1614, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6f44));
        hbErrorMsg(1617, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(12)) {
                call3_09223cf0(10, 12, 11);
            } else if (isInState(11)) {
                trace.info(S(0x99e6250), S(0x99e5c8c), S(0x99e5d90), S(0x99e5c74));
                call1_09221b08(11);
                call1_09223808(18);
                call1_09223840(22);
                m_act_76 = 22;
            } else if (isInState(23)) {
                call3_09223cf0(6, 23, 10);
            } else if (isInState(9)) {
                call3_09223cf0(6, 9, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09228868[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09228a20 __asm__("d_09d83500");
extern const char *const names09228a20[] __asm__("d_099e7044");
class F09228a20 {
public:
    void trigger() __asm__("FUN_09228a20");
    int isInState(int s) __asm__("FUN_09221acc");
    void call3_09223cf0(int p, int f, int t) __asm__("FUN_09223cf0");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[84];
    int m_act_84;
    char m_pad1[164];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09228a20::trigger()
{
    CHBTrace trace(&tr09228a20);
    trace.info(S(0x99e6550), S(0x99e6f68));
    if (m_sub.m_state == 59) {
        hbAssertFailed(1546, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6f68));
        hbErrorMsg(1549, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                trace.info(S(0x99e6250), S(0x99e5cbc), S(0x99e5d74), S(0x99e5ca8));
                call1_09221b08(13);
                call1_09223808(20);
                call1_09223840(21);
                m_act_84 = 21;
            } else if (isInState(9)) {
                call3_09223cf0(6, 9, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09228a20[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09228ddc __asm__("d_09d83500");
extern const char *const names09228ddc[] __asm__("d_099e7044");
class F09228ddc {
public:
    void trigger() __asm__("FUN_09228ddc");
    int isInState(int s) __asm__("FUN_09221acc");
    void call1_09221b08(int s) __asm__("FUN_09221b08");
    void call1_09223808(int s) __asm__("FUN_09223808");
    void call1_09223840(int s) __asm__("FUN_09223840");
    char m_pad0[32];
    char *m_owner_32;
    char m_pad1[12];
    int m_act_48;
    char m_pad2[200];
    struct { char p[24]; int m_state; int m_inAction; } m_sub;
};
void F09228ddc::trigger()
{
    CHBTrace trace(&tr09228ddc);
    trace.info(S(0x99e6550), S(0x99e6fa4));
    if (m_sub.m_state == 59) {
        hbAssertFailed(1157, S(0x99e6124));
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(S(0x99e61a4), S(0x99e61d8), S(0x99e6fa4));
        hbErrorMsg(1160, S(0x99e6124), msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                trace.info(S(0x99e6250), S(0x99e5be4), S(0x99e5e28), S(0x99e5bc8));
                call1_09221b08(4);
                (*(void (**)(char *, const int &))(*(char **)m_owner_32 + 148))(m_owner_32, 0);
                call1_09223808(27);
                call1_09223840(28);
                m_act_48 = 28;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x99e61e8), names09228ddc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
