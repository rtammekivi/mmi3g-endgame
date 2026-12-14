/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#define S(x) ((const char *)(x))
extern const CHBTraceInfo tr0841a5b4 __asm__("d_09cdb51c");
extern const char *const names0841a5b4[] __asm__("d_0950d61c");
class T0841a5b4 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841a5b4");
};
void T0841a5b4::trigger(int a)
{
    CHBTrace trace(&tr0841a5b4);
    trace.info(S(0x950ca54), S(0x950cae0));
    if (m_state == 16) {
        hbAssertFailed(5590, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cae0));
        hbErrorMsg(5593, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 516))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841a5b4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841a9c0 __asm__("d_09cdb51c");
extern const char *const names0841a9c0[] __asm__("d_0950d61c");
class T0841a9c0 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841a9c0");
};
void T0841a9c0::trigger(int a)
{
    CHBTrace trace(&tr0841a9c0);
    trace.info(S(0x950ca54), S(0x950cb44));
    if (m_state == 16) {
        hbAssertFailed(5419, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cb44));
        hbErrorMsg(5422, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 500))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841a9c0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841adf4 __asm__("d_09cdb51c");
extern const char *const names0841adf4[] __asm__("d_0950d61c");
class T0841adf4 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841adf4");
};
void T0841adf4::trigger(int a)
{
    CHBTrace trace(&tr0841adf4);
    trace.info(S(0x950ca54), S(0x950cbb8));
    if (m_state == 16) {
        hbAssertFailed(5248, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cbb8));
        hbErrorMsg(5251, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 484))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841adf4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841b208 __asm__("d_09cdb51c");
extern const char *const names0841b208[] __asm__("d_0950d61c");
class T0841b208 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841b208");
};
void T0841b208::trigger(int a)
{
    CHBTrace trace(&tr0841b208);
    trace.info(S(0x950ca54), S(0x950cc08));
    if (m_state == 16) {
        hbAssertFailed(5077, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cc08));
        hbErrorMsg(5080, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 468))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841b208[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841b500 __asm__("d_09cdb51c");
extern const char *const names0841b500[] __asm__("d_0950d61c");
class T0841b500 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841b500");
};
void T0841b500::trigger(int a)
{
    CHBTrace trace(&tr0841b500);
    trace.info(S(0x950ca54), S(0x950cc6c));
    if (m_state == 16) {
        hbAssertFailed(4958, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cc6c));
        hbErrorMsg(4961, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 456))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841b500[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841b930 __asm__("d_09cdb51c");
extern const char *const names0841b930[] __asm__("d_0950d61c");
class T0841b930 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841b930");
};
void T0841b930::trigger(int a)
{
    CHBTrace trace(&tr0841b930);
    trace.info(S(0x950ca54), S(0x950ccdc));
    if (m_state == 16) {
        hbAssertFailed(4787, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ccdc));
        hbErrorMsg(4790, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 440))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841b930[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841bd44 __asm__("d_09cdb51c");
extern const char *const names0841bd44[] __asm__("d_0950d61c");
class T0841bd44 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841bd44");
};
void T0841bd44::trigger(int a)
{
    CHBTrace trace(&tr0841bd44);
    trace.info(S(0x950ca54), S(0x950cd2c));
    if (m_state == 16) {
        hbAssertFailed(4616, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cd2c));
        hbErrorMsg(4619, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 424))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841bd44[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841c024 __asm__("d_09cdb51c");
extern const char *const names0841c024[] __asm__("d_0950d61c");
class T0841c024 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841c024");
};
void T0841c024::trigger(int a)
{
    CHBTrace trace(&tr0841c024);
    trace.info(S(0x950ca54), S(0x950cda0));
    if (m_state == 16) {
        hbAssertFailed(4497, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cda0));
        hbErrorMsg(4500, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 412))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841c024[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841c42c __asm__("d_09cdb51c");
extern const char *const names0841c42c[] __asm__("d_0950d61c");
class T0841c42c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841c42c");
};
void T0841c42c::trigger(int a)
{
    CHBTrace trace(&tr0841c42c);
    trace.info(S(0x950ca54), S(0x950ce00));
    if (m_state == 16) {
        hbAssertFailed(4326, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950ce00));
        hbErrorMsg(4329, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 400))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841c42c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841d134 __asm__("d_09cdb51c");
extern const char *const names0841d134[] __asm__("d_0950d61c");
class T0841d134 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841d134");
};
void T0841d134::trigger(int a)
{
    CHBTrace trace(&tr0841d134);
    trace.info(S(0x950ca54), S(0x950cf0c));
    if (m_state == 16) {
        hbAssertFailed(3791, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cf0c));
        hbErrorMsg(3794, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 276))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841d134[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841d914 __asm__("d_09cdb51c");
extern const char *const names0841d914[] __asm__("d_0950d61c");
class T0841d914 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841d914");
};
void T0841d914::trigger(int a)
{
    CHBTrace trace(&tr0841d914);
    trace.info(S(0x950ca54), S(0x950cf90));
    if (m_state == 16) {
        hbAssertFailed(3464, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cf90));
        hbErrorMsg(3467, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 248))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841d914[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841dbe4 __asm__("d_09cdb51c");
extern const char *const names0841dbe4[] __asm__("d_0950d61c");
class T0841dbe4 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841dbe4");
};
void T0841dbe4::trigger(int a)
{
    CHBTrace trace(&tr0841dbe4);
    trace.info(S(0x950ca54), S(0x950cfcc));
    if (m_state == 16) {
        hbAssertFailed(3345, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950cfcc));
        hbErrorMsg(3348, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 236))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841dbe4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841deb4 __asm__("d_09cdb51c");
extern const char *const names0841deb4[] __asm__("d_0950d61c");
class T0841deb4 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841deb4");
};
void T0841deb4::trigger(int a)
{
    CHBTrace trace(&tr0841deb4);
    trace.info(S(0x950ca54), S(0x950d010));
    if (m_state == 16) {
        hbAssertFailed(3226, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d010));
        hbErrorMsg(3229, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 224))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841deb4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e17c __asm__("d_09cdb51c");
extern const char *const names0841e17c[] __asm__("d_0950d61c");
class T0841e17c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841e17c");
};
void T0841e17c::trigger(int a)
{
    CHBTrace trace(&tr0841e17c);
    trace.info(S(0x950ca54), S(0x950d048));
    if (m_state == 16) {
        hbAssertFailed(3107, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d048));
        hbErrorMsg(3110, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 212))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e17c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e444 __asm__("d_09cdb51c");
extern const char *const names0841e444[] __asm__("d_0950d61c");
class T0841e444 {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841e444");
};
void T0841e444::trigger(int a)
{
    CHBTrace trace(&tr0841e444);
    trace.info(S(0x950ca54), S(0x950d080));
    if (m_state == 16) {
        hbAssertFailed(2988, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d080));
        hbErrorMsg(2991, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 200))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e444[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0841e70c __asm__("d_09cdb51c");
extern const char *const names0841e70c[] __asm__("d_0950d61c");
class T0841e70c {
public:
    char m_p0[4];
    char *m_owner;
    char m_p1[56];
    char m_s0[12];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_0841a240");
    void trigger(int a) __asm__("FUN_0841e70c");
};
void T0841e70c::trigger(int a)
{
    CHBTrace trace(&tr0841e70c);
    trace.info(S(0x950ca54), S(0x950d0c4));
    if (m_state == 16) {
        hbAssertFailed(2869, S(0x950c9d0));
    } else if (m_busy) {
        CHBFormatString msg(S(0x950ca7c), S(0x950cab0), S(0x950d0c4));
        hbErrorMsg(2872, S(0x950c9d0), msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(S(0x950ca2c), S(0x950c884), S(0x950c884), S(0x950c874));
                (*(void (**)(char *, int))(*(char **)m_owner + 188))(m_owner, a);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(S(0x950cac4), names0841e70c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
