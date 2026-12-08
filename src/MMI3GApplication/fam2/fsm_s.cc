/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:           _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a4cf4 __asm__("d_09ce1490");
extern const char name085a4cf4[] __asm__("s_09579568");
extern const char file085a4cf4[] __asm__("s_095794dc");
extern const char msgIllegal085a4cf4[] __asm__("s_09579590");
extern const char class085a4cf4[] __asm__("s_095795c4");
extern const char msgNotProc085a4cf4[] __asm__("s_095795d0");
extern const char msgFmt085a4cf4[] __asm__("s_09579550");
extern const char *const stateNames085a4cf4[] __asm__("d_095799ec");
struct Sub085a4cf4 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a4cf4 {
public:
    char m_0[188];
    Sub085a4cf4 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a4cf4");
};
void T085a4cf4::trigger()
{
    CHBTrace trace(&trace085a4cf4);
    trace.info(msgFmt085a4cf4, name085a4cf4);
    if (m_sub.m_state == 54) {
        hbAssertFailed(2911, file085a4cf4);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a4cf4, class085a4cf4, name085a4cf4);
        hbErrorMsg(2914, file085a4cf4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 43);
            } else if (check(2)) {
                trans(1, 2, 24);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a4cf4, stateNames085a4cf4[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a5de8 __asm__("d_09ce1490");
extern const char name085a5de8[] __asm__("s_09579698");
extern const char file085a5de8[] __asm__("s_095794dc");
extern const char msgIllegal085a5de8[] __asm__("s_09579590");
extern const char class085a5de8[] __asm__("s_095795c4");
extern const char msgNotProc085a5de8[] __asm__("s_095795d0");
extern const char msgFmt085a5de8[] __asm__("s_09579550");
extern const char *const stateNames085a5de8[] __asm__("d_095799ec");
struct Sub085a5de8 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a5de8 {
public:
    char m_0[188];
    Sub085a5de8 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a5de8");
};
void T085a5de8::trigger()
{
    CHBTrace trace(&trace085a5de8);
    trace.info(msgFmt085a5de8, name085a5de8);
    if (m_sub.m_state == 54) {
        hbAssertFailed(2162, file085a5de8);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a5de8, class085a5de8, name085a5de8);
        hbErrorMsg(2165, file085a5de8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 48);
            } else if (check(25)) {
                trans(0, 25, 48);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a5de8, stateNames085a5de8[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a636c __asm__("d_09ce1490");
extern const char name085a636c[] __asm__("s_09579724");
extern const char file085a636c[] __asm__("s_095794dc");
extern const char msgIllegal085a636c[] __asm__("s_09579590");
extern const char class085a636c[] __asm__("s_095795c4");
extern const char msgNotProc085a636c[] __asm__("s_095795d0");
extern const char msgFmt085a636c[] __asm__("s_09579550");
extern const char *const stateNames085a636c[] __asm__("d_095799ec");
struct Sub085a636c {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a636c {
public:
    char m_0[188];
    Sub085a636c m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a636c");
};
void T085a636c::trigger()
{
    CHBTrace trace(&trace085a636c);
    trace.info(msgFmt085a636c, name085a636c);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1919, file085a636c);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a636c, class085a636c, name085a636c);
        hbErrorMsg(1922, file085a636c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 33);
            } else if (check(2)) {
                trans(1, 2, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a636c, stateNames085a636c[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a64b0 __asm__("d_09ce1490");
extern const char name085a64b0[] __asm__("s_09579740");
extern const char file085a64b0[] __asm__("s_095794dc");
extern const char msgIllegal085a64b0[] __asm__("s_09579590");
extern const char class085a64b0[] __asm__("s_095795c4");
extern const char msgNotProc085a64b0[] __asm__("s_095795d0");
extern const char msgFmt085a64b0[] __asm__("s_09579550");
extern const char *const stateNames085a64b0[] __asm__("d_095799ec");
struct Sub085a64b0 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a64b0 {
public:
    char m_0[188];
    Sub085a64b0 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a64b0");
};
void T085a64b0::trigger()
{
    CHBTrace trace(&trace085a64b0);
    trace.info(msgFmt085a64b0, name085a64b0);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1860, file085a64b0);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a64b0, class085a64b0, name085a64b0);
        hbErrorMsg(1863, file085a64b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 32);
            } else if (check(2)) {
                trans(1, 2, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a64b0, stateNames085a64b0[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a65f4 __asm__("d_09ce1490");
extern const char name085a65f4[] __asm__("s_09579758");
extern const char file085a65f4[] __asm__("s_095794dc");
extern const char msgIllegal085a65f4[] __asm__("s_09579590");
extern const char class085a65f4[] __asm__("s_095795c4");
extern const char msgNotProc085a65f4[] __asm__("s_095795d0");
extern const char msgFmt085a65f4[] __asm__("s_09579550");
extern const char *const stateNames085a65f4[] __asm__("d_095799ec");
struct Sub085a65f4 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a65f4 {
public:
    char m_0[188];
    Sub085a65f4 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a65f4");
};
void T085a65f4::trigger()
{
    CHBTrace trace(&trace085a65f4);
    trace.info(msgFmt085a65f4, name085a65f4);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1801, file085a65f4);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a65f4, class085a65f4, name085a65f4);
        hbErrorMsg(1804, file085a65f4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 31);
            } else if (check(2)) {
                trans(1, 2, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a65f4, stateNames085a65f4[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a6738 __asm__("d_09ce1490");
extern const char name085a6738[] __asm__("s_09579774");
extern const char file085a6738[] __asm__("s_095794dc");
extern const char msgIllegal085a6738[] __asm__("s_09579590");
extern const char class085a6738[] __asm__("s_095795c4");
extern const char msgNotProc085a6738[] __asm__("s_095795d0");
extern const char msgFmt085a6738[] __asm__("s_09579550");
extern const char *const stateNames085a6738[] __asm__("d_095799ec");
struct Sub085a6738 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a6738 {
public:
    char m_0[188];
    Sub085a6738 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a6738");
};
void T085a6738::trigger()
{
    CHBTrace trace(&trace085a6738);
    trace.info(msgFmt085a6738, name085a6738);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1742, file085a6738);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a6738, class085a6738, name085a6738);
        hbErrorMsg(1745, file085a6738, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 30);
            } else if (check(2)) {
                trans(1, 2, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a6738, stateNames085a6738[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a6aac __asm__("d_09ce1490");
extern const char name085a6aac[] __asm__("s_095797bc");
extern const char file085a6aac[] __asm__("s_095794dc");
extern const char msgIllegal085a6aac[] __asm__("s_09579590");
extern const char class085a6aac[] __asm__("s_095795c4");
extern const char msgNotProc085a6aac[] __asm__("s_095795d0");
extern const char msgFmt085a6aac[] __asm__("s_09579550");
extern const char *const stateNames085a6aac[] __asm__("d_095799ec");
struct Sub085a6aac {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a6aac {
public:
    char m_0[188];
    Sub085a6aac m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a6aac");
};
void T085a6aac::trigger()
{
    CHBTrace trace(&trace085a6aac);
    trace.info(msgFmt085a6aac, name085a6aac);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1562, file085a6aac);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a6aac, class085a6aac, name085a6aac);
        hbErrorMsg(1565, file085a6aac, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 29);
            } else if (check(2)) {
                trans(1, 2, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a6aac, stateNames085a6aac[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a6bf0 __asm__("d_09ce1490");
extern const char name085a6bf0[] __asm__("s_095797dc");
extern const char file085a6bf0[] __asm__("s_095794dc");
extern const char msgIllegal085a6bf0[] __asm__("s_09579590");
extern const char class085a6bf0[] __asm__("s_095795c4");
extern const char msgNotProc085a6bf0[] __asm__("s_095795d0");
extern const char msgFmt085a6bf0[] __asm__("s_09579550");
extern const char *const stateNames085a6bf0[] __asm__("d_095799ec");
struct Sub085a6bf0 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a6bf0 {
public:
    char m_0[188];
    Sub085a6bf0 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a6bf0");
};
void T085a6bf0::trigger()
{
    CHBTrace trace(&trace085a6bf0);
    trace.info(msgFmt085a6bf0, name085a6bf0);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1503, file085a6bf0);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a6bf0, class085a6bf0, name085a6bf0);
        hbErrorMsg(1506, file085a6bf0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 28);
            } else if (check(2)) {
                trans(1, 2, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a6bf0, stateNames085a6bf0[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a6d34 __asm__("d_09ce1490");
extern const char name085a6d34[] __asm__("s_09579800");
extern const char file085a6d34[] __asm__("s_095794dc");
extern const char msgIllegal085a6d34[] __asm__("s_09579590");
extern const char class085a6d34[] __asm__("s_095795c4");
extern const char msgNotProc085a6d34[] __asm__("s_095795d0");
extern const char msgFmt085a6d34[] __asm__("s_09579550");
extern const char *const stateNames085a6d34[] __asm__("d_095799ec");
struct Sub085a6d34 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a6d34 {
public:
    char m_0[188];
    Sub085a6d34 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a6d34");
};
void T085a6d34::trigger()
{
    CHBTrace trace(&trace085a6d34);
    trace.info(msgFmt085a6d34, name085a6d34);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1444, file085a6d34);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a6d34, class085a6d34, name085a6d34);
        hbErrorMsg(1447, file085a6d34, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 26);
            } else if (check(2)) {
                trans(1, 2, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a6d34, stateNames085a6d34[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a8304 __asm__("d_09ce1490");
extern const char name085a8304[] __asm__("s_0957992c");
extern const char file085a8304[] __asm__("s_095794dc");
extern const char msgIllegal085a8304[] __asm__("s_09579590");
extern const char class085a8304[] __asm__("s_095795c4");
extern const char msgNotProc085a8304[] __asm__("s_095795d0");
extern const char msgFmt085a8304[] __asm__("s_09579550");
extern const char *const stateNames085a8304[] __asm__("d_095799ec");
struct Sub085a8304 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a8304 {
public:
    char m_0[188];
    Sub085a8304 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a8304");
};
void T085a8304::trigger()
{
    CHBTrace trace(&trace085a8304);
    trace.info(msgFmt085a8304, name085a8304);
    if (m_sub.m_state == 54) {
        hbAssertFailed(475, file085a8304);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a8304, class085a8304, name085a8304);
        hbErrorMsg(478, file085a8304, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 36);
            } else if (check(2)) {
                trans(1, 2, 11);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a8304, stateNames085a8304[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}
