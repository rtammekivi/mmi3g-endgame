/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:          _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo tr080e6154 __asm__("d_09a6c95c");
extern const char *const names080e6154[] __asm__("d_093e5a0c");
extern const char s0080e6154[] __asm__("s_093e544c");
extern const char s1080e6154[] __asm__("s_093e5464");
extern const char file080e6154[] __asm__("s_093e5230");
extern const char f0080e6154[] __asm__("s_093e5300");
extern const char f1080e6154[] __asm__("s_093e5334");
extern const char t0080e6154[] __asm__("s_093e5158");
extern const char t1080e6154[] __asm__("s_093e5164");
extern const char t2080e6154[] __asm__("s_093e5290");
extern const char u080e6154[] __asm__("s_093e5340");
class F080e6154 {
public:
    void trigger(int a1) __asm__("FUN_080e6154");
    int isInState(int s) __asm__("FUN_080e58e0");
    char m_pad0[16];
    char *m_owner;
    char m_pad1[52];
    int m_state;
    int m_inAction;
};
void F080e6154::trigger(int a1)
{
    CHBTrace trace(&tr080e6154);
    trace.info(s0080e6154, s1080e6154);
    if (m_state == 12) {
        hbAssertFailed(1682, file080e6154);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e6154, f1080e6154, s1080e6154);
        hbErrorMsg(1685, file080e6154, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(t2080e6154, t1080e6154, t1080e6154, t0080e6154);
                (*(void (**)(char *, int))(*(char **)m_owner + 120))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e6154, names080e6154[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr080e63e4 __asm__("d_09a6c95c");
extern const char *const names080e63e4[] __asm__("d_093e5a0c");
extern const char s0080e63e4[] __asm__("s_093e544c");
extern const char s1080e63e4[] __asm__("s_093e54ac");
extern const char file080e63e4[] __asm__("s_093e5230");
extern const char f0080e63e4[] __asm__("s_093e5300");
extern const char f1080e63e4[] __asm__("s_093e5334");
extern const char t0080e63e4[] __asm__("s_093e5158");
extern const char t1080e63e4[] __asm__("s_093e5164");
extern const char t2080e63e4[] __asm__("s_093e5290");
extern const char u080e63e4[] __asm__("s_093e5340");
class F080e63e4 {
public:
    void trigger(int a1) __asm__("FUN_080e63e4");
    int isInState(int s) __asm__("FUN_080e58e0");
    char m_pad0[16];
    char *m_owner;
    char m_pad1[52];
    int m_state;
    int m_inAction;
};
void F080e63e4::trigger(int a1)
{
    CHBTrace trace(&tr080e63e4);
    trace.info(s0080e63e4, s1080e63e4);
    if (m_state == 12) {
        hbAssertFailed(1578, file080e63e4);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e63e4, f1080e63e4, s1080e63e4);
        hbErrorMsg(1581, file080e63e4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(t2080e63e4, t1080e63e4, t1080e63e4, t0080e63e4);
                (*(void (**)(char *, int))(*(char **)m_owner + 112))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e63e4, names080e63e4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr080e6530 __asm__("d_09a6c95c");
extern const char *const names080e6530[] __asm__("d_093e5a0c");
extern const char s0080e6530[] __asm__("s_093e544c");
extern const char s1080e6530[] __asm__("s_093e54c8");
extern const char file080e6530[] __asm__("s_093e5230");
extern const char f0080e6530[] __asm__("s_093e5300");
extern const char f1080e6530[] __asm__("s_093e5334");
extern const char t0080e6530[] __asm__("s_093e5158");
extern const char t1080e6530[] __asm__("s_093e5164");
extern const char t2080e6530[] __asm__("s_093e5290");
extern const char u080e6530[] __asm__("s_093e5340");
class F080e6530 {
public:
    void trigger(int a1) __asm__("FUN_080e6530");
    int isInState(int s) __asm__("FUN_080e58e0");
    char m_pad0[16];
    char *m_owner;
    char m_pad1[52];
    int m_state;
    int m_inAction;
};
void F080e6530::trigger(int a1)
{
    CHBTrace trace(&tr080e6530);
    trace.info(s0080e6530, s1080e6530);
    if (m_state == 12) {
        hbAssertFailed(1526, file080e6530);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e6530, f1080e6530, s1080e6530);
        hbErrorMsg(1529, file080e6530, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(t2080e6530, t1080e6530, t1080e6530, t0080e6530);
                (*(void (**)(char *, int))(*(char **)m_owner + 104))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e6530, names080e6530[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr080e667c __asm__("d_09a6c95c");
extern const char *const names080e667c[] __asm__("d_093e5a0c");
extern const char s0080e667c[] __asm__("s_093e544c");
extern const char s1080e667c[] __asm__("s_093e54f0");
extern const char file080e667c[] __asm__("s_093e5230");
extern const char f0080e667c[] __asm__("s_093e5300");
extern const char f1080e667c[] __asm__("s_093e5334");
extern const char t0080e667c[] __asm__("s_093e5158");
extern const char t1080e667c[] __asm__("s_093e5164");
extern const char t2080e667c[] __asm__("s_093e5290");
extern const char u080e667c[] __asm__("s_093e5340");
class F080e667c {
public:
    void trigger(int a1) __asm__("FUN_080e667c");
    int isInState(int s) __asm__("FUN_080e58e0");
    char m_pad0[16];
    char *m_owner;
    char m_pad1[52];
    int m_state;
    int m_inAction;
};
void F080e667c::trigger(int a1)
{
    CHBTrace trace(&tr080e667c);
    trace.info(s0080e667c, s1080e667c);
    if (m_state == 12) {
        hbAssertFailed(1474, file080e667c);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e667c, f1080e667c, s1080e667c);
        hbErrorMsg(1477, file080e667c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(t2080e667c, t1080e667c, t1080e667c, t0080e667c);
                (*(void (**)(char *, int))(*(char **)m_owner + 100))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e667c, names080e667c[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr080e67c8 __asm__("d_09a6c95c");
extern const char *const names080e67c8[] __asm__("d_093e5a0c");
extern const char s0080e67c8[] __asm__("s_093e544c");
extern const char s1080e67c8[] __asm__("s_093e5514");
extern const char file080e67c8[] __asm__("s_093e5230");
extern const char f0080e67c8[] __asm__("s_093e5300");
extern const char f1080e67c8[] __asm__("s_093e5334");
extern const char t0080e67c8[] __asm__("s_093e5158");
extern const char t1080e67c8[] __asm__("s_093e5164");
extern const char t2080e67c8[] __asm__("s_093e5290");
extern const char u080e67c8[] __asm__("s_093e5340");
class F080e67c8 {
public:
    void trigger(int a1) __asm__("FUN_080e67c8");
    int isInState(int s) __asm__("FUN_080e58e0");
    char m_pad0[16];
    char *m_owner;
    char m_pad1[52];
    int m_state;
    int m_inAction;
};
void F080e67c8::trigger(int a1)
{
    CHBTrace trace(&tr080e67c8);
    trace.info(s0080e67c8, s1080e67c8);
    if (m_state == 12) {
        hbAssertFailed(1422, file080e67c8);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e67c8, f1080e67c8, s1080e67c8);
        hbErrorMsg(1425, file080e67c8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(t2080e67c8, t1080e67c8, t1080e67c8, t0080e67c8);
                (*(void (**)(char *, int))(*(char **)m_owner + 96))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e67c8, names080e67c8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr080e6ed0 __asm__("d_09a6c95c");
extern const char *const names080e6ed0[] __asm__("d_093e5a0c");
extern const char s0080e6ed0[] __asm__("s_093e544c");
extern const char s1080e6ed0[] __asm__("s_093e56a8");
extern const char file080e6ed0[] __asm__("s_093e5230");
extern const char f0080e6ed0[] __asm__("s_093e5300");
extern const char f1080e6ed0[] __asm__("s_093e5334");
extern const char t0080e6ed0[] __asm__("s_093e5158");
extern const char t1080e6ed0[] __asm__("s_093e5164");
extern const char t2080e6ed0[] __asm__("s_093e5290");
extern const char u080e6ed0[] __asm__("s_093e5340");
class F080e6ed0 {
public:
    void trigger(int a1) __asm__("FUN_080e6ed0");
    int isInState(int s) __asm__("FUN_080e58e0");
    char m_pad0[16];
    char *m_owner;
    char m_pad1[52];
    int m_state;
    int m_inAction;
};
void F080e6ed0::trigger(int a1)
{
    CHBTrace trace(&tr080e6ed0);
    trace.info(s0080e6ed0, s1080e6ed0);
    if (m_state == 12) {
        hbAssertFailed(1162, file080e6ed0);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e6ed0, f1080e6ed0, s1080e6ed0);
        hbErrorMsg(1165, file080e6ed0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(t2080e6ed0, t1080e6ed0, t1080e6ed0, t0080e6ed0);
                (*(void (**)(char *, int))(*(char **)m_owner + 76))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e6ed0, names080e6ed0[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr080e72e8 __asm__("d_09a6c95c");
extern const char *const names080e72e8[] __asm__("d_093e5a0c");
extern const char s0080e72e8[] __asm__("s_093e544c");
extern const char s1080e72e8[] __asm__("s_093e574c");
extern const char file080e72e8[] __asm__("s_093e5230");
extern const char f0080e72e8[] __asm__("s_093e5300");
extern const char f1080e72e8[] __asm__("s_093e5334");
extern const char t0080e72e8[] __asm__("s_093e5158");
extern const char t1080e72e8[] __asm__("s_093e5164");
extern const char t2080e72e8[] __asm__("s_093e5290");
extern const char u080e72e8[] __asm__("s_093e5340");
class F080e72e8 {
public:
    void trigger(int a1) __asm__("FUN_080e72e8");
    int isInState(int s) __asm__("FUN_080e58e0");
    char m_pad0[16];
    char *m_owner;
    char m_pad1[52];
    int m_state;
    int m_inAction;
};
void F080e72e8::trigger(int a1)
{
    CHBTrace trace(&tr080e72e8);
    trace.info(s0080e72e8, s1080e72e8);
    if (m_state == 12) {
        hbAssertFailed(1006, file080e72e8);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e72e8, f1080e72e8, s1080e72e8);
        hbErrorMsg(1009, file080e72e8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                trace.info(t2080e72e8, t1080e72e8, t1080e72e8, t0080e72e8);
                (*(void (**)(char *, int))(*(char **)m_owner + 64))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e72e8, names080e72e8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0834e1d4 __asm__("d_09cd8e70");
extern const char *const names0834e1d4[] __asm__("d_094914a8");
extern const char s00834e1d4[] __asm__("s_09490e60");
extern const char s10834e1d4[] __asm__("s_09490eac");
extern const char file0834e1d4[] __asm__("s_09490d08");
extern const char f00834e1d4[] __asm__("s_09490d84");
extern const char f10834e1d4[] __asm__("s_09490db8");
extern const char t00834e1d4[] __asm__("s_09490c8c");
extern const char t10834e1d4[] __asm__("s_09490cac");
extern const char t20834e1d4[] __asm__("s_09490dcc");
extern const char u0834e1d4[] __asm__("s_09490df4");
class F0834e1d4 {
public:
    void trigger(int a1) __asm__("FUN_0834e1d4");
    int isInState(int s) __asm__("FUN_0834da80");
    char m_pad0[32];
    char *m_owner;
    char m_pad1[36];
    int m_state;
    int m_inAction;
};
void F0834e1d4::trigger(int a1)
{
    CHBTrace trace(&tr0834e1d4);
    trace.info(s00834e1d4, s10834e1d4);
    if (m_state == 8) {
        hbAssertFailed(2250, file0834e1d4);
    } else if (m_inAction) {
        CHBFormatString msg(f00834e1d4, f10834e1d4, s10834e1d4);
        hbErrorMsg(2253, file0834e1d4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(t20834e1d4, t10834e1d4, t10834e1d4, t00834e1d4);
                (*(void (**)(char *, int))(*(char **)m_owner + 92))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u0834e1d4, names0834e1d4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0834f690 __asm__("d_09cd8e70");
extern const char *const names0834f690[] __asm__("d_094914a8");
extern const char s00834f690[] __asm__("s_09490e60");
extern const char s10834f690[] __asm__("s_09491078");
extern const char file0834f690[] __asm__("s_09490d08");
extern const char f00834f690[] __asm__("s_09490d84");
extern const char f10834f690[] __asm__("s_09490db8");
extern const char t00834f690[] __asm__("s_09490c8c");
extern const char t10834f690[] __asm__("s_09490cac");
extern const char t20834f690[] __asm__("s_09490dcc");
extern const char u0834f690[] __asm__("s_09490df4");
class F0834f690 {
public:
    void trigger(int a1) __asm__("FUN_0834f690");
    int isInState(int s) __asm__("FUN_0834da80");
    char m_pad0[32];
    char *m_owner;
    char m_pad1[36];
    int m_state;
    int m_inAction;
};
void F0834f690::trigger(int a1)
{
    CHBTrace trace(&tr0834f690);
    trace.info(s00834f690, s10834f690);
    if (m_state == 8) {
        hbAssertFailed(1359, file0834f690);
    } else if (m_inAction) {
        CHBFormatString msg(f00834f690, f10834f690, s10834f690);
        hbErrorMsg(1362, file0834f690, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                trace.info(t20834f690, t10834f690, t10834f690, t00834f690);
                (*(void (**)(char *, int))(*(char **)m_owner + 76))(m_owner, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u0834f690, names0834f690[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}
