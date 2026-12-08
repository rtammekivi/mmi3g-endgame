/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:             _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a4e38 __asm__("d_09ce1490");
extern const char name085a4e38[] __asm__("s_095795ec");
extern const char file085a4e38[] __asm__("s_095794dc");
extern const char msgIllegal085a4e38[] __asm__("s_09579590");
extern const char class085a4e38[] __asm__("s_095795c4");
extern const char msgNotProc085a4e38[] __asm__("s_095795d0");
extern const char msgFmt085a4e38[] __asm__("s_09579550");
extern const char *const stateNames085a4e38[] __asm__("d_095799ec");
struct Sub085a4e38 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a4e38 {
public:
    char m_0[188];
    Sub085a4e38 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a4e38");
};
void T085a4e38::trigger()
{
    CHBTrace trace(&trace085a4e38);
    trace.info(msgFmt085a4e38, name085a4e38);
    if (m_sub.m_state == 54) {
        hbAssertFailed(2863, file085a4e38);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a4e38, class085a4e38, name085a4e38);
        hbErrorMsg(2866, file085a4e38, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 35);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a4e38, stateNames085a4e38[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a4f60 __asm__("d_09ce1490");
extern const char name085a4f60[] __asm__("s_09579608");
extern const char file085a4f60[] __asm__("s_095794dc");
extern const char msgIllegal085a4f60[] __asm__("s_09579590");
extern const char class085a4f60[] __asm__("s_095795c4");
extern const char msgNotProc085a4f60[] __asm__("s_095795d0");
extern const char msgFmt085a4f60[] __asm__("s_09579550");
extern const char *const stateNames085a4f60[] __asm__("d_095799ec");
struct Sub085a4f60 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a4f60 {
public:
    char m_0[188];
    Sub085a4f60 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a4f60");
};
void T085a4f60::trigger()
{
    CHBTrace trace(&trace085a4f60);
    trace.info(msgFmt085a4f60, name085a4f60);
    if (m_sub.m_state == 54) {
        hbAssertFailed(2815, file085a4f60);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a4f60, class085a4f60, name085a4f60);
        hbErrorMsg(2818, file085a4f60, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 34);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a4f60, stateNames085a4f60[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a5088 __asm__("d_09ce1490");
extern const char name085a5088[] __asm__("s_0957962c");
extern const char file085a5088[] __asm__("s_095794dc");
extern const char msgIllegal085a5088[] __asm__("s_09579590");
extern const char class085a5088[] __asm__("s_095795c4");
extern const char msgNotProc085a5088[] __asm__("s_095795d0");
extern const char msgFmt085a5088[] __asm__("s_09579550");
extern const char *const stateNames085a5088[] __asm__("d_095799ec");
struct Sub085a5088 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a5088 {
public:
    char m_0[188];
    Sub085a5088 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a5088");
};
void T085a5088::trigger()
{
    CHBTrace trace(&trace085a5088);
    trace.info(msgFmt085a5088, name085a5088);
    if (m_sub.m_state == 54) {
        hbAssertFailed(2767, file085a5088);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a5088, class085a5088, name085a5088);
        hbErrorMsg(2770, file085a5088, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(27)) {
                trans(25, 27, 40);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a5088, stateNames085a5088[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a5f2c __asm__("d_09ce1490");
extern const char name085a5f2c[] __asm__("s_095796b0");
extern const char file085a5f2c[] __asm__("s_095794dc");
extern const char msgIllegal085a5f2c[] __asm__("s_09579590");
extern const char class085a5f2c[] __asm__("s_095795c4");
extern const char msgNotProc085a5f2c[] __asm__("s_095795d0");
extern const char msgFmt085a5f2c[] __asm__("s_09579550");
extern const char *const stateNames085a5f2c[] __asm__("d_095799ec");
struct Sub085a5f2c {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a5f2c {
public:
    char m_0[188];
    Sub085a5f2c m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a5f2c");
};
void T085a5f2c::trigger()
{
    CHBTrace trace(&trace085a5f2c);
    trace.info(msgFmt085a5f2c, name085a5f2c);
    if (m_sub.m_state == 54) {
        hbAssertFailed(2114, file085a5f2c);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a5f2c, class085a5f2c, name085a5f2c);
        hbErrorMsg(2117, file085a5f2c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 19);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a5f2c, stateNames085a5f2c[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a6244 __asm__("d_09ce1490");
extern const char name085a6244[] __asm__("s_09579708");
extern const char file085a6244[] __asm__("s_095794dc");
extern const char msgIllegal085a6244[] __asm__("s_09579590");
extern const char class085a6244[] __asm__("s_095795c4");
extern const char msgNotProc085a6244[] __asm__("s_095795d0");
extern const char msgFmt085a6244[] __asm__("s_09579550");
extern const char *const stateNames085a6244[] __asm__("d_095799ec");
struct Sub085a6244 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a6244 {
public:
    char m_0[188];
    Sub085a6244 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a6244");
};
void T085a6244::trigger()
{
    CHBTrace trace(&trace085a6244);
    trace.info(msgFmt085a6244, name085a6244);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1978, file085a6244);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a6244, class085a6244, name085a6244);
        hbErrorMsg(1981, file085a6244, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a6244, stateNames085a6244[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a6e78 __asm__("d_09ce1490");
extern const char name085a6e78[] __asm__("s_0957981c");
extern const char file085a6e78[] __asm__("s_095794dc");
extern const char msgIllegal085a6e78[] __asm__("s_09579590");
extern const char class085a6e78[] __asm__("s_095795c4");
extern const char msgNotProc085a6e78[] __asm__("s_095795d0");
extern const char msgFmt085a6e78[] __asm__("s_09579550");
extern const char *const stateNames085a6e78[] __asm__("d_095799ec");
struct Sub085a6e78 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a6e78 {
public:
    char m_0[188];
    Sub085a6e78 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a6e78");
};
void T085a6e78::trigger()
{
    CHBTrace trace(&trace085a6e78);
    trace.info(msgFmt085a6e78, name085a6e78);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1396, file085a6e78);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a6e78, class085a6e78, name085a6e78);
        hbErrorMsg(1399, file085a6e78, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 14);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a6e78, stateNames085a6e78[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a6fa0 __asm__("d_09ce1490");
extern const char name085a6fa0[] __asm__("s_09579844");
extern const char file085a6fa0[] __asm__("s_095794dc");
extern const char msgIllegal085a6fa0[] __asm__("s_09579590");
extern const char class085a6fa0[] __asm__("s_095795c4");
extern const char msgNotProc085a6fa0[] __asm__("s_095795d0");
extern const char msgFmt085a6fa0[] __asm__("s_09579550");
extern const char *const stateNames085a6fa0[] __asm__("d_095799ec");
struct Sub085a6fa0 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a6fa0 {
public:
    char m_0[188];
    Sub085a6fa0 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a6fa0");
};
void T085a6fa0::trigger()
{
    CHBTrace trace(&trace085a6fa0);
    trace.info(msgFmt085a6fa0, name085a6fa0);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1348, file085a6fa0);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a6fa0, class085a6fa0, name085a6fa0);
        hbErrorMsg(1351, file085a6fa0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 15);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a6fa0, stateNames085a6fa0[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a70c8 __asm__("d_09ce1490");
extern const char name085a70c8[] __asm__("s_0957985c");
extern const char file085a70c8[] __asm__("s_095794dc");
extern const char msgIllegal085a70c8[] __asm__("s_09579590");
extern const char class085a70c8[] __asm__("s_095795c4");
extern const char msgNotProc085a70c8[] __asm__("s_095795d0");
extern const char msgFmt085a70c8[] __asm__("s_09579550");
extern const char *const stateNames085a70c8[] __asm__("d_095799ec");
struct Sub085a70c8 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a70c8 {
public:
    char m_0[188];
    Sub085a70c8 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a70c8");
};
void T085a70c8::trigger()
{
    CHBTrace trace(&trace085a70c8);
    trace.info(msgFmt085a70c8, name085a70c8);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1300, file085a70c8);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a70c8, class085a70c8, name085a70c8);
        hbErrorMsg(1303, file085a70c8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 16);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a70c8, stateNames085a70c8[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a71f0 __asm__("d_09ce1490");
extern const char name085a71f0[] __asm__("s_0957988c");
extern const char file085a71f0[] __asm__("s_095794dc");
extern const char msgIllegal085a71f0[] __asm__("s_09579590");
extern const char class085a71f0[] __asm__("s_095795c4");
extern const char msgNotProc085a71f0[] __asm__("s_095795d0");
extern const char msgFmt085a71f0[] __asm__("s_09579550");
extern const char *const stateNames085a71f0[] __asm__("d_095799ec");
struct Sub085a71f0 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a71f0 {
public:
    char m_0[188];
    Sub085a71f0 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a71f0");
};
void T085a71f0::trigger()
{
    CHBTrace trace(&trace085a71f0);
    trace.info(msgFmt085a71f0, name085a71f0);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1252, file085a71f0);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a71f0, class085a71f0, name085a71f0);
        hbErrorMsg(1255, file085a71f0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 13);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a71f0, stateNames085a71f0[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a7318 __asm__("d_09ce1490");
extern const char name085a7318[] __asm__("s_095798a4");
extern const char file085a7318[] __asm__("s_095794dc");
extern const char msgIllegal085a7318[] __asm__("s_09579590");
extern const char class085a7318[] __asm__("s_095795c4");
extern const char msgNotProc085a7318[] __asm__("s_095795d0");
extern const char msgFmt085a7318[] __asm__("s_09579550");
extern const char *const stateNames085a7318[] __asm__("d_095799ec");
struct Sub085a7318 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a7318 {
public:
    char m_0[188];
    Sub085a7318 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a7318");
};
void T085a7318::trigger()
{
    CHBTrace trace(&trace085a7318);
    trace.info(msgFmt085a7318, name085a7318);
    if (m_sub.m_state == 54) {
        hbAssertFailed(1204, file085a7318);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a7318, class085a7318, name085a7318);
        hbErrorMsg(1207, file085a7318, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 12);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a7318, stateNames085a7318[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a8448 __asm__("d_09ce1490");
extern const char name085a8448[] __asm__("s_09579948");
extern const char file085a8448[] __asm__("s_095794dc");
extern const char msgIllegal085a8448[] __asm__("s_09579590");
extern const char class085a8448[] __asm__("s_095795c4");
extern const char msgNotProc085a8448[] __asm__("s_095795d0");
extern const char msgFmt085a8448[] __asm__("s_09579550");
extern const char *const stateNames085a8448[] __asm__("d_095799ec");
struct Sub085a8448 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a8448 {
public:
    char m_0[188];
    Sub085a8448 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a8448");
};
void T085a8448::trigger()
{
    CHBTrace trace(&trace085a8448);
    trace.info(msgFmt085a8448, name085a8448);
    if (m_sub.m_state == 54) {
        hbAssertFailed(427, file085a8448);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a8448, class085a8448, name085a8448);
        hbErrorMsg(430, file085a8448, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 25);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a8448, stateNames085a8448[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a8570 __asm__("d_09ce1490");
extern const char name085a8570[] __asm__("s_09579958");
extern const char file085a8570[] __asm__("s_095794dc");
extern const char msgIllegal085a8570[] __asm__("s_09579590");
extern const char class085a8570[] __asm__("s_095795c4");
extern const char msgNotProc085a8570[] __asm__("s_095795d0");
extern const char msgFmt085a8570[] __asm__("s_09579550");
extern const char *const stateNames085a8570[] __asm__("d_095799ec");
struct Sub085a8570 {
    char m_p[40];
    int m_state;
    int m_busy;
};
class T085a8570 {
public:
    char m_0[188];
    Sub085a8570 m_sub;
    int check(int s) __asm__("FUN_085a4078");
    void trans(int a, int b, int c) __asm__("FUN_085a475c");
    void trigger() __asm__("FUN_085a8570");
};
void T085a8570::trigger()
{
    CHBTrace trace(&trace085a8570);
    trace.info(msgFmt085a8570, name085a8570);
    if (m_sub.m_state == 54) {
        hbAssertFailed(379, file085a8570);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal085a8570, class085a8570, name085a8570);
        hbErrorMsg(382, file085a8570, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(25)) {
                trans(0, 25, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a8570, stateNames085a8570[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}
