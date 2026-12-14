/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                              _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

struct FSMSub {
    char m_0[24];
    int m_state;
    int m_inAction;
};
extern const CHBTraceInfo tr09223d84 __asm__("d_09d83500");
extern const char *const names09223d84[] __asm__("d_099e7044");
class F09223d84 {
public:
    void trigger() __asm__("FUN_09223d84");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09223d84::trigger()
{
    CHBTrace trace(&tr09223d84);
    trace.info((const char *)0x99e615c, (const char *)0x99e6624);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4922, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e662c);
        hbErrorMsg(4925, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(32)) {
                transition(31, 32, 37);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09223d84[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09223ff8 __asm__("d_09d83500");
extern const char *const names09223ff8[] __asm__("d_099e7044");
class F09223ff8 {
public:
    void trigger() __asm__("FUN_09223ff8");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09223ff8::trigger()
{
    CHBTrace trace(&tr09223ff8);
    trace.info((const char *)0x99e615c, (const char *)0x99e6670);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4815, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6678);
        hbErrorMsg(4818, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(32)) {
                transition(31, 32, 35);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09223ff8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224124 __asm__("d_09d83500");
extern const char *const names09224124[] __asm__("d_099e7044");
class F09224124 {
public:
    void trigger() __asm__("FUN_09224124");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09224124::trigger()
{
    CHBTrace trace(&tr09224124);
    trace.info((const char *)0x99e615c, (const char *)0x99e6688);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4730, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6690);
        hbErrorMsg(4733, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(32)) {
                transition(31, 32, 33);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09224124[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092243c8 __asm__("d_09d83500");
extern const char *const names092243c8[] __asm__("d_099e7044");
class F092243c8 {
public:
    void trigger() __asm__("FUN_092243c8");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092243c8::trigger()
{
    CHBTrace trace(&tr092243c8);
    trace.info((const char *)0x99e615c, (const char *)0x99e66e0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4549, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e66f0);
        hbErrorMsg(4552, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(46)) {
                transition(45, 46, 47);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names092243c8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092244f4 __asm__("d_09d83500");
extern const char *const names092244f4[] __asm__("d_099e7044");
class F092244f4 {
public:
    void trigger() __asm__("FUN_092244f4");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092244f4::trigger()
{
    CHBTrace trace(&tr092244f4);
    trace.info((const char *)0x99e615c, (const char *)0x99e6708);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4444, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6720);
        hbErrorMsg(4447, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(29)) {
                transition(3, 29, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names092244f4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224620 __asm__("d_09d83500");
extern const char *const names09224620[] __asm__("d_099e7044");
class F09224620 {
public:
    void trigger() __asm__("FUN_09224620");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09224620::trigger()
{
    CHBTrace trace(&tr09224620);
    trace.info((const char *)0x99e615c, (const char *)0x99e6740);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4396, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6758);
        hbErrorMsg(4399, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(7)) {
                transition(6, 7, 24);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09224620[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0922474c __asm__("d_09d83500");
extern const char *const names0922474c[] __asm__("d_099e7044");
class F0922474c {
public:
    void trigger() __asm__("FUN_0922474c");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F0922474c::trigger()
{
    CHBTrace trace(&tr0922474c);
    trace.info((const char *)0x99e615c, (const char *)0x99e677c);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4348, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e678c);
        hbErrorMsg(4351, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(57)) {
                transition(1, 57, 58);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names0922474c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224878 __asm__("d_09d83500");
extern const char *const names09224878[] __asm__("d_099e7044");
class F09224878 {
public:
    void trigger() __asm__("FUN_09224878");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09224878::trigger()
{
    CHBTrace trace(&tr09224878);
    trace.info((const char *)0x99e615c, (const char *)0x99e67a8);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4300, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e67c0);
        hbErrorMsg(4303, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(14)) {
                transition(13, 14, 15);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09224878[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092249a4 __asm__("d_09d83500");
extern const char *const names092249a4[] __asm__("d_099e7044");
class F092249a4 {
public:
    void trigger() __asm__("FUN_092249a4");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092249a4::trigger()
{
    CHBTrace trace(&tr092249a4);
    trace.info((const char *)0x99e615c, (const char *)0x99e67e0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4136, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e67f8);
        hbErrorMsg(4139, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(22)) {
                transition(10, 22, 11);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names092249a4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224c30 __asm__("d_09d83500");
extern const char *const names09224c30[] __asm__("d_099e7044");
class F09224c30 {
public:
    void trigger() __asm__("FUN_09224c30");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09224c30::trigger()
{
    CHBTrace trace(&tr09224c30);
    trace.info((const char *)0x99e615c, (const char *)0x99e683c);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3709, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e684c);
        hbErrorMsg(3712, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(1, 2, 55);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09224c30[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224d5c __asm__("d_09d83500");
extern const char *const names09224d5c[] __asm__("d_099e7044");
class F09224d5c {
public:
    void trigger() __asm__("FUN_09224d5c");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09224d5c::trigger()
{
    CHBTrace trace(&tr09224d5c);
    trace.info((const char *)0x99e615c, (const char *)0x99e6868);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3661, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6878);
        hbErrorMsg(3664, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(31)) {
                transition(3, 31, 25);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09224d5c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09224fe8 __asm__("d_09d83500");
extern const char *const names09224fe8[] __asm__("d_099e7044");
class F09224fe8 {
public:
    void trigger() __asm__("FUN_09224fe8");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09224fe8::trigger()
{
    CHBTrace trace(&tr09224fe8);
    trace.info((const char *)0x99e615c, (const char *)0x99e68bc);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3506, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e68cc);
        hbErrorMsg(3509, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                transition(2, 3, 40);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09224fe8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225114 __asm__("d_09d83500");
extern const char *const names09225114[] __asm__("d_099e7044");
class F09225114 {
public:
    void trigger() __asm__("FUN_09225114");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225114::trigger()
{
    CHBTrace trace(&tr09225114);
    trace.info((const char *)0x99e615c, (const char *)0x99e68e8);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3364, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e68fc);
        hbErrorMsg(3367, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(5)) {
                transition(4, 5, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225114[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225240 __asm__("d_09d83500");
extern const char *const names09225240[] __asm__("d_099e7044");
class F09225240 {
public:
    void trigger() __asm__("FUN_09225240");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225240::trigger()
{
    CHBTrace trace(&tr09225240);
    trace.info((const char *)0x99e6480, (const char *)0x99e6918);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3125, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6928);
        hbErrorMsg(3128, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(54)) {
                transition(1, 54, 57);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225240[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0922536c __asm__("d_09d83500");
extern const char *const names0922536c[] __asm__("d_099e7044");
class F0922536c {
public:
    void trigger() __asm__("FUN_0922536c");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F0922536c::trigger()
{
    CHBTrace trace(&tr0922536c);
    trace.info((const char *)0x99e6480, (const char *)0x99e6940);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3025, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6958);
        hbErrorMsg(3028, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                transition(2, 3, 40);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names0922536c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225728 __asm__("d_09d83500");
extern const char *const names09225728[] __asm__("d_099e7044");
class F09225728 {
public:
    void trigger() __asm__("FUN_09225728");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225728::trigger()
{
    CHBTrace trace(&tr09225728);
    trace.info((const char *)0x99e6480, (const char *)0x99e69dc);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2754, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e69f8);
        hbErrorMsg(2757, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(10)) {
                transition(6, 10, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225728[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225854 __asm__("d_09d83500");
extern const char *const names09225854[] __asm__("d_099e7044");
class F09225854 {
public:
    void trigger() __asm__("FUN_09225854");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225854::trigger()
{
    CHBTrace trace(&tr09225854);
    trace.info((const char *)0x99e6480, (const char *)0x99e6a1c);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2706, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6a3c);
        hbErrorMsg(2709, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(39)) {
                transition(2, 39, 40);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225854[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225980 __asm__("d_09d83500");
extern const char *const names09225980[] __asm__("d_099e7044");
class F09225980 {
public:
    void trigger() __asm__("FUN_09225980");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225980::trigger()
{
    CHBTrace trace(&tr09225980);
    trace.info((const char *)0x99e6480, (const char *)0x99e6a64);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2658, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6a78);
        hbErrorMsg(2661, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(10)) {
                transition(6, 10, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225980[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225aac __asm__("d_09d83500");
extern const char *const names09225aac[] __asm__("d_099e7044");
class F09225aac {
public:
    void trigger() __asm__("FUN_09225aac");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225aac::trigger()
{
    CHBTrace trace(&tr09225aac);
    trace.info((const char *)0x99e6550, (const char *)0x99e6a98);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2610, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6a98);
        hbErrorMsg(2613, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                transition(2, 3, 40);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225aac[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225bd4 __asm__("d_09d83500");
extern const char *const names09225bd4[] __asm__("d_099e7044");
class F09225bd4 {
public:
    void trigger() __asm__("FUN_09225bd4");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225bd4::trigger()
{
    CHBTrace trace(&tr09225bd4);
    trace.info((const char *)0x99e6550, (const char *)0x99e6ab0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2457, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6ab0);
        hbErrorMsg(2460, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(42)) {
                transition(2, 42, 52);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225bd4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225cfc __asm__("d_09d83500");
extern const char *const names09225cfc[] __asm__("d_099e7044");
class F09225cfc {
public:
    void trigger() __asm__("FUN_09225cfc");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225cfc::trigger()
{
    CHBTrace trace(&tr09225cfc);
    trace.info((const char *)0x99e6550, (const char *)0x99e6ad0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2409, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6ad0);
        hbErrorMsg(2412, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(58)) {
                transition(1, 58, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225cfc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225e24 __asm__("d_09d83500");
extern const char *const names09225e24[] __asm__("d_099e7044");
class F09225e24 {
public:
    void trigger() __asm__("FUN_09225e24");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225e24::trigger()
{
    CHBTrace trace(&tr09225e24);
    trace.info((const char *)0x99e6550, (const char *)0x99e6aec);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2304, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6aec);
        hbErrorMsg(2307, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(52)) {
                transition(2, 52, 41);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225e24[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09225f4c __asm__("d_09d83500");
extern const char *const names09225f4c[] __asm__("d_099e7044");
class F09225f4c {
public:
    void trigger() __asm__("FUN_09225f4c");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09225f4c::trigger()
{
    CHBTrace trace(&tr09225f4c);
    trace.info((const char *)0x99e6550, (const char *)0x99e6b0c);
    if (m_sub.m_state == 59) {
        hbAssertFailed(2256, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6b0c);
        hbErrorMsg(2259, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(39)) {
                transition(2, 39, 43);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09225f4c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092261e8 __asm__("d_09d83500");
extern const char *const names092261e8[] __asm__("d_099e7044");
class F092261e8 {
public:
    void trigger() __asm__("FUN_092261e8");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092261e8::trigger()
{
    CHBTrace trace(&tr092261e8);
    trace.info((const char *)0x99e6550, (const char *)0x99e6b50);
    if (m_sub.m_state == 59) {
        hbAssertFailed(1928, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6b50);
        hbErrorMsg(1931, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(29)) {
                transition(3, 29, 31);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names092261e8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226310 __asm__("d_09d83500");
extern const char *const names09226310[] __asm__("d_099e7044");
class F09226310 {
public:
    void trigger() __asm__("FUN_09226310");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09226310::trigger()
{
    CHBTrace trace(&tr09226310);
    trace.info((const char *)0x99e6550, (const char *)0x99e6b74);
    if (m_sub.m_state == 59) {
        hbAssertFailed(1752, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6b74);
        hbErrorMsg(1755, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(17)) {
                transition(16, 17, 18);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09226310[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226438 __asm__("d_09d83500");
extern const char *const names09226438[] __asm__("d_099e7044");
class F09226438 {
public:
    void trigger() __asm__("FUN_09226438");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09226438::trigger()
{
    CHBTrace trace(&tr09226438);
    trace.info((const char *)0x99e6550, (const char *)0x99e6b90);
    if (m_sub.m_state == 59) {
        hbAssertFailed(1704, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6b90);
        hbErrorMsg(1707, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(44)) {
                transition(2, 44, 39);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09226438[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226560 __asm__("d_09d83500");
extern const char *const names09226560[] __asm__("d_099e7044");
class F09226560 {
public:
    void trigger() __asm__("FUN_09226560");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09226560::trigger()
{
    CHBTrace trace(&tr09226560);
    trace.info((const char *)0x99e6550, (const char *)0x99e6bb0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(1498, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6bb0);
        hbErrorMsg(1501, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(41)) {
                transition(2, 41, 44);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09226560[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09226688 __asm__("d_09d83500");
extern const char *const names09226688[] __asm__("d_099e7044");
class F09226688 {
public:
    void trigger() __asm__("FUN_09226688");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09226688::trigger()
{
    CHBTrace trace(&tr09226688);
    trace.info((const char *)0x99e6550, (const char *)0x99e6bd0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(1450, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6bd0);
        hbErrorMsg(1453, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(15)) {
                transition(13, 15, 19);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names09226688[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092269dc __asm__("d_09d83500");
extern const char *const names092269dc[] __asm__("d_099e7044");
class F092269dc {
public:
    void trigger() __asm__("FUN_092269dc");
    int isInState(int s) __asm__("FUN_09221acc");
    void transition(int p, int f, int t) __asm__("FUN_09223cf0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092269dc::trigger()
{
    CHBTrace trace(&tr092269dc);
    trace.info((const char *)0x99e6550, (const char *)0x99e6c08);
    if (m_sub.m_state == 59) {
        hbAssertFailed(999, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6c08);
        hbErrorMsg(1002, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(15)) {
                transition(13, 15, 20);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x99e61e8, names092269dc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
