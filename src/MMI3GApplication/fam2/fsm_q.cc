/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a3bfc __asm__("d_09ce1478");
extern const char name085a3bfc[] __asm__("s_09578c78");
extern const char file085a3bfc[] __asm__("s_09578b1c");
extern const char msgIllegal085a3bfc[] __asm__("s_09578bd0");
extern const char class085a3bfc[] __asm__("s_09578c04");
extern const char msgNotProc085a3bfc[] __asm__("s_09578c18");
extern const char msgFmt085a3bfc[] __asm__("s_09578ba0");
extern const char *const stateNames085a3bfc[] __asm__("d_09578db4");
class T085a3bfc {
public:
    char m_0[40];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a33cc");
    void trans(int a, int b, int c) __asm__("FUN_085a34a4");
    void trigger() __asm__("FUN_085a3bfc");
};
void T085a3bfc::trigger()
{
    CHBTrace trace(&trace085a3bfc);
    trace.info(msgFmt085a3bfc, name085a3bfc);
    if (m_state == 7) {
        hbAssertFailed(244, file085a3bfc);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a3bfc, class085a3bfc, name085a3bfc);
        hbErrorMsg(247, file085a3bfc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a3bfc, stateNames085a3bfc[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a3d18 __asm__("d_09ce1478");
extern const char name085a3d18[] __asm__("s_09578cb4");
extern const char file085a3d18[] __asm__("s_09578b1c");
extern const char msgIllegal085a3d18[] __asm__("s_09578bd0");
extern const char class085a3d18[] __asm__("s_09578c04");
extern const char msgNotProc085a3d18[] __asm__("s_09578c18");
extern const char msgFmt085a3d18[] __asm__("s_09578ba0");
extern const char *const stateNames085a3d18[] __asm__("d_09578db4");
class T085a3d18 {
public:
    char m_0[40];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a33cc");
    void trans(int a, int b, int c) __asm__("FUN_085a34a4");
    void trigger() __asm__("FUN_085a3d18");
};
void T085a3d18::trigger()
{
    CHBTrace trace(&trace085a3d18);
    trace.info(msgFmt085a3d18, name085a3d18);
    if (m_state == 7) {
        hbAssertFailed(196, file085a3d18);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a3d18, class085a3d18, name085a3d18);
        hbErrorMsg(199, file085a3d18, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a3d18, stateNames085a3d18[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a3e34 __asm__("d_09ce1478");
extern const char name085a3e34[] __asm__("s_09578ce8");
extern const char file085a3e34[] __asm__("s_09578b1c");
extern const char msgIllegal085a3e34[] __asm__("s_09578bd0");
extern const char class085a3e34[] __asm__("s_09578c04");
extern const char msgNotProc085a3e34[] __asm__("s_09578c18");
extern const char msgFmt085a3e34[] __asm__("s_09578ba0");
extern const char *const stateNames085a3e34[] __asm__("d_09578db4");
class T085a3e34 {
public:
    char m_0[40];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a33cc");
    void trans(int a, int b, int c) __asm__("FUN_085a34a4");
    void trigger() __asm__("FUN_085a3e34");
};
void T085a3e34::trigger()
{
    CHBTrace trace(&trace085a3e34);
    trace.info(msgFmt085a3e34, name085a3e34);
    if (m_state == 7) {
        hbAssertFailed(148, file085a3e34);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a3e34, class085a3e34, name085a3e34);
        hbErrorMsg(151, file085a3e34, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a3e34, stateNames085a3e34[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a8c00 __asm__("d_09ce14a8");
extern const char name085a8c00[] __asm__("s_09579d48");
extern const char file085a8c00[] __asm__("s_09579cb4");
extern const char msgIllegal085a8c00[] __asm__("s_09579d68");
extern const char class085a8c00[] __asm__("s_09579d9c");
extern const char msgNotProc085a8c00[] __asm__("s_09579dac");
extern const char msgFmt085a8c00[] __asm__("s_09579d30");
extern const char *const stateNames085a8c00[] __asm__("d_09579f14");
class T085a8c00 {
public:
    char m_0[44];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a8a84");
    void trans(int a, int b, int c) __asm__("FUN_085a8b6c");
    void trigger() __asm__("FUN_085a8c00");
};
void T085a8c00::trigger()
{
    CHBTrace trace(&trace085a8c00);
    trace.info(msgFmt085a8c00, name085a8c00);
    if (m_state == 8) {
        hbAssertFailed(523, file085a8c00);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a8c00, class085a8c00, name085a8c00);
        hbErrorMsg(526, file085a8c00, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a8c00, stateNames085a8c00[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a8d1c __asm__("d_09ce14a8");
extern const char name085a8d1c[] __asm__("s_09579dc8");
extern const char file085a8d1c[] __asm__("s_09579cb4");
extern const char msgIllegal085a8d1c[] __asm__("s_09579d68");
extern const char class085a8d1c[] __asm__("s_09579d9c");
extern const char msgNotProc085a8d1c[] __asm__("s_09579dac");
extern const char msgFmt085a8d1c[] __asm__("s_09579d30");
extern const char *const stateNames085a8d1c[] __asm__("d_09579f14");
class T085a8d1c {
public:
    char m_0[44];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a8a84");
    void trans(int a, int b, int c) __asm__("FUN_085a8b6c");
    void trigger() __asm__("FUN_085a8d1c");
};
void T085a8d1c::trigger()
{
    CHBTrace trace(&trace085a8d1c);
    trace.info(msgFmt085a8d1c, name085a8d1c);
    if (m_state == 8) {
        hbAssertFailed(475, file085a8d1c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a8d1c, class085a8d1c, name085a8d1c);
        hbErrorMsg(478, file085a8d1c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a8d1c, stateNames085a8d1c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a8e38 __asm__("d_09ce14a8");
extern const char name085a8e38[] __asm__("s_09579de0");
extern const char file085a8e38[] __asm__("s_09579cb4");
extern const char msgIllegal085a8e38[] __asm__("s_09579d68");
extern const char class085a8e38[] __asm__("s_09579d9c");
extern const char msgNotProc085a8e38[] __asm__("s_09579dac");
extern const char msgFmt085a8e38[] __asm__("s_09579d30");
extern const char *const stateNames085a8e38[] __asm__("d_09579f14");
class T085a8e38 {
public:
    char m_0[44];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a8a84");
    void trans(int a, int b, int c) __asm__("FUN_085a8b6c");
    void trigger() __asm__("FUN_085a8e38");
};
void T085a8e38::trigger()
{
    CHBTrace trace(&trace085a8e38);
    trace.info(msgFmt085a8e38, name085a8e38);
    if (m_state == 8) {
        hbAssertFailed(427, file085a8e38);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a8e38, class085a8e38, name085a8e38);
        hbErrorMsg(430, file085a8e38, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a8e38, stateNames085a8e38[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a8f54 __asm__("d_09ce14a8");
extern const char name085a8f54[] __asm__("s_09579e04");
extern const char file085a8f54[] __asm__("s_09579cb4");
extern const char msgIllegal085a8f54[] __asm__("s_09579d68");
extern const char class085a8f54[] __asm__("s_09579d9c");
extern const char msgNotProc085a8f54[] __asm__("s_09579dac");
extern const char msgFmt085a8f54[] __asm__("s_09579d30");
extern const char *const stateNames085a8f54[] __asm__("d_09579f14");
class T085a8f54 {
public:
    char m_0[44];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a8a84");
    void trans(int a, int b, int c) __asm__("FUN_085a8b6c");
    void trigger() __asm__("FUN_085a8f54");
};
void T085a8f54::trigger()
{
    CHBTrace trace(&trace085a8f54);
    trace.info(msgFmt085a8f54, name085a8f54);
    if (m_state == 8) {
        hbAssertFailed(379, file085a8f54);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a8f54, class085a8f54, name085a8f54);
        hbErrorMsg(382, file085a8f54, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a8f54, stateNames085a8f54[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a9070 __asm__("d_09ce14a8");
extern const char name085a9070[] __asm__("s_09579e24");
extern const char file085a9070[] __asm__("s_09579cb4");
extern const char msgIllegal085a9070[] __asm__("s_09579d68");
extern const char class085a9070[] __asm__("s_09579d9c");
extern const char msgNotProc085a9070[] __asm__("s_09579dac");
extern const char msgFmt085a9070[] __asm__("s_09579d30");
extern const char *const stateNames085a9070[] __asm__("d_09579f14");
class T085a9070 {
public:
    char m_0[44];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a8a84");
    void trans(int a, int b, int c) __asm__("FUN_085a8b6c");
    void trigger() __asm__("FUN_085a9070");
};
void T085a9070::trigger()
{
    CHBTrace trace(&trace085a9070);
    trace.info(msgFmt085a9070, name085a9070);
    if (m_state == 8) {
        hbAssertFailed(331, file085a9070);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a9070, class085a9070, name085a9070);
        hbErrorMsg(334, file085a9070, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a9070, stateNames085a9070[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a9b1c __asm__("d_09ce14c0");
extern const char name085a9b1c[] __asm__("s_0957a158");
extern const char file085a9b1c[] __asm__("s_0957a05c");
extern const char msgIllegal085a9b1c[] __asm__("s_0957a100");
extern const char class085a9b1c[] __asm__("s_0957a134");
extern const char msgNotProc085a9b1c[] __asm__("s_0957a13c");
extern const char msgFmt085a9b1c[] __asm__("s_0957a0c8");
extern const char *const stateNames085a9b1c[] __asm__("d_0957a29c");
class T085a9b1c {
public:
    char m_0[40];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a9788");
    void trans(int a, int b, int c) __asm__("FUN_085a9874");
    void trigger() __asm__("FUN_085a9b1c");
};
void T085a9b1c::trigger()
{
    CHBTrace trace(&trace085a9b1c);
    trace.info(msgFmt085a9b1c, name085a9b1c);
    if (m_state == 7) {
        hbAssertFailed(374, file085a9b1c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a9b1c, class085a9b1c, name085a9b1c);
        hbErrorMsg(377, file085a9b1c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a9b1c, stateNames085a9b1c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a9c38 __asm__("d_09ce14c0");
extern const char name085a9c38[] __asm__("s_0957a180");
extern const char file085a9c38[] __asm__("s_0957a05c");
extern const char msgIllegal085a9c38[] __asm__("s_0957a100");
extern const char class085a9c38[] __asm__("s_0957a134");
extern const char msgNotProc085a9c38[] __asm__("s_0957a13c");
extern const char msgFmt085a9c38[] __asm__("s_0957a0c8");
extern const char *const stateNames085a9c38[] __asm__("d_0957a29c");
class T085a9c38 {
public:
    char m_0[40];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a9788");
    void trans(int a, int b, int c) __asm__("FUN_085a9874");
    void trigger() __asm__("FUN_085a9c38");
};
void T085a9c38::trigger()
{
    CHBTrace trace(&trace085a9c38);
    trace.info(msgFmt085a9c38, name085a9c38);
    if (m_state == 7) {
        hbAssertFailed(326, file085a9c38);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a9c38, class085a9c38, name085a9c38);
        hbErrorMsg(329, file085a9c38, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(4)) {
                trans(2, 4, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a9c38, stateNames085a9c38[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a9d54 __asm__("d_09ce14c0");
extern const char name085a9d54[] __asm__("s_0957a198");
extern const char file085a9d54[] __asm__("s_0957a05c");
extern const char msgIllegal085a9d54[] __asm__("s_0957a100");
extern const char class085a9d54[] __asm__("s_0957a134");
extern const char msgNotProc085a9d54[] __asm__("s_0957a13c");
extern const char msgFmt085a9d54[] __asm__("s_0957a0c8");
extern const char *const stateNames085a9d54[] __asm__("d_0957a29c");
class T085a9d54 {
public:
    char m_0[40];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a9788");
    void trans(int a, int b, int c) __asm__("FUN_085a9874");
    void trigger() __asm__("FUN_085a9d54");
};
void T085a9d54::trigger()
{
    CHBTrace trace(&trace085a9d54);
    trace.info(msgFmt085a9d54, name085a9d54);
    if (m_state == 7) {
        hbAssertFailed(278, file085a9d54);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a9d54, class085a9d54, name085a9d54);
        hbErrorMsg(281, file085a9d54, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(3)) {
                trans(2, 3, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a9d54, stateNames085a9d54[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085a9f5c __asm__("d_09ce14c0");
extern const char name085a9f5c[] __asm__("s_0957a1f0");
extern const char file085a9f5c[] __asm__("s_0957a05c");
extern const char msgIllegal085a9f5c[] __asm__("s_0957a100");
extern const char class085a9f5c[] __asm__("s_0957a134");
extern const char msgNotProc085a9f5c[] __asm__("s_0957a13c");
extern const char msgFmt085a9f5c[] __asm__("s_0957a0c8");
extern const char *const stateNames085a9f5c[] __asm__("d_0957a29c");
class T085a9f5c {
public:
    char m_0[40];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085a9788");
    void trans(int a, int b, int c) __asm__("FUN_085a9874");
    void trigger() __asm__("FUN_085a9f5c");
};
void T085a9f5c::trigger()
{
    CHBTrace trace(&trace085a9f5c);
    trace.info(msgFmt085a9f5c, name085a9f5c);
    if (m_state == 7) {
        hbAssertFailed(193, file085a9f5c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085a9f5c, class085a9f5c, name085a9f5c);
        hbErrorMsg(196, file085a9f5c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(0, 2, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085a9f5c, stateNames085a9f5c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085aa828 __asm__("d_09ce14d8");
extern const char name085aa828[] __asm__("s_0957a5a8");
extern const char file085aa828[] __asm__("s_0957a48c");
extern const char msgIllegal085aa828[] __asm__("s_0957a54c");
extern const char class085aa828[] __asm__("s_0957a580");
extern const char msgNotProc085aa828[] __asm__("s_0957a58c");
extern const char msgFmt085aa828[] __asm__("s_0957a500");
extern const char *const stateNames085aa828[] __asm__("d_0957a7a8");
class T085aa828 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085aa828");
};
void T085aa828::trigger()
{
    CHBTrace trace(&trace085aa828);
    trace.info(msgFmt085aa828, name085aa828);
    if (m_state == 11) {
        hbAssertFailed(757, file085aa828);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085aa828, class085aa828, name085aa828);
        hbErrorMsg(760, file085aa828, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085aa828, stateNames085aa828[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085aa944 __asm__("d_09ce14d8");
extern const char name085aa944[] __asm__("s_0957a5d8");
extern const char file085aa944[] __asm__("s_0957a48c");
extern const char msgIllegal085aa944[] __asm__("s_0957a54c");
extern const char class085aa944[] __asm__("s_0957a580");
extern const char msgNotProc085aa944[] __asm__("s_0957a58c");
extern const char msgFmt085aa944[] __asm__("s_0957a500");
extern const char *const stateNames085aa944[] __asm__("d_0957a7a8");
class T085aa944 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085aa944");
};
void T085aa944::trigger()
{
    CHBTrace trace(&trace085aa944);
    trace.info(msgFmt085aa944, name085aa944);
    if (m_state == 11) {
        hbAssertFailed(709, file085aa944);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085aa944, class085aa944, name085aa944);
        hbErrorMsg(712, file085aa944, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085aa944, stateNames085aa944[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085aaa60 __asm__("d_09ce14d8");
extern const char name085aaa60[] __asm__("s_0957a5fc");
extern const char file085aaa60[] __asm__("s_0957a48c");
extern const char msgIllegal085aaa60[] __asm__("s_0957a54c");
extern const char class085aaa60[] __asm__("s_0957a580");
extern const char msgNotProc085aaa60[] __asm__("s_0957a58c");
extern const char msgFmt085aaa60[] __asm__("s_0957a500");
extern const char *const stateNames085aaa60[] __asm__("d_0957a7a8");
class T085aaa60 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085aaa60");
};
void T085aaa60::trigger()
{
    CHBTrace trace(&trace085aaa60);
    trace.info(msgFmt085aaa60, name085aaa60);
    if (m_state == 11) {
        hbAssertFailed(661, file085aaa60);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085aaa60, class085aaa60, name085aaa60);
        hbErrorMsg(664, file085aaa60, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085aaa60, stateNames085aaa60[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085aab7c __asm__("d_09ce14d8");
extern const char name085aab7c[] __asm__("s_0957a61c");
extern const char file085aab7c[] __asm__("s_0957a48c");
extern const char msgIllegal085aab7c[] __asm__("s_0957a54c");
extern const char class085aab7c[] __asm__("s_0957a580");
extern const char msgNotProc085aab7c[] __asm__("s_0957a58c");
extern const char msgFmt085aab7c[] __asm__("s_0957a500");
extern const char *const stateNames085aab7c[] __asm__("d_0957a7a8");
class T085aab7c {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085aab7c");
};
void T085aab7c::trigger()
{
    CHBTrace trace(&trace085aab7c);
    trace.info(msgFmt085aab7c, name085aab7c);
    if (m_state == 11) {
        hbAssertFailed(613, file085aab7c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085aab7c, class085aab7c, name085aab7c);
        hbErrorMsg(616, file085aab7c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085aab7c, stateNames085aab7c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085aac98 __asm__("d_09ce14d8");
extern const char name085aac98[] __asm__("s_0957a63c");
extern const char file085aac98[] __asm__("s_0957a48c");
extern const char msgIllegal085aac98[] __asm__("s_0957a54c");
extern const char class085aac98[] __asm__("s_0957a580");
extern const char msgNotProc085aac98[] __asm__("s_0957a58c");
extern const char msgFmt085aac98[] __asm__("s_0957a500");
extern const char *const stateNames085aac98[] __asm__("d_0957a7a8");
class T085aac98 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085aac98");
};
void T085aac98::trigger()
{
    CHBTrace trace(&trace085aac98);
    trace.info(msgFmt085aac98, name085aac98);
    if (m_state == 11) {
        hbAssertFailed(565, file085aac98);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085aac98, class085aac98, name085aac98);
        hbErrorMsg(568, file085aac98, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085aac98, stateNames085aac98[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085aadb4 __asm__("d_09ce14d8");
extern const char name085aadb4[] __asm__("s_0957a65c");
extern const char file085aadb4[] __asm__("s_0957a48c");
extern const char msgIllegal085aadb4[] __asm__("s_0957a54c");
extern const char class085aadb4[] __asm__("s_0957a580");
extern const char msgNotProc085aadb4[] __asm__("s_0957a58c");
extern const char msgFmt085aadb4[] __asm__("s_0957a500");
extern const char *const stateNames085aadb4[] __asm__("d_0957a7a8");
class T085aadb4 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085aadb4");
};
void T085aadb4::trigger()
{
    CHBTrace trace(&trace085aadb4);
    trace.info(msgFmt085aadb4, name085aadb4);
    if (m_state == 11) {
        hbAssertFailed(517, file085aadb4);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085aadb4, class085aadb4, name085aadb4);
        hbErrorMsg(520, file085aadb4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085aadb4, stateNames085aadb4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085ab260 __asm__("d_09ce14d8");
extern const char name085ab260[] __asm__("s_0957a6b4");
extern const char file085ab260[] __asm__("s_0957a48c");
extern const char msgIllegal085ab260[] __asm__("s_0957a54c");
extern const char class085ab260[] __asm__("s_0957a580");
extern const char msgNotProc085ab260[] __asm__("s_0957a58c");
extern const char msgFmt085ab260[] __asm__("s_0957a500");
extern const char *const stateNames085ab260[] __asm__("d_0957a7a8");
class T085ab260 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085ab260");
};
void T085ab260::trigger()
{
    CHBTrace trace(&trace085ab260);
    trace.info(msgFmt085ab260, name085ab260);
    if (m_state == 11) {
        hbAssertFailed(295, file085ab260);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085ab260, class085ab260, name085ab260);
        hbErrorMsg(298, file085ab260, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085ab260, stateNames085ab260[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace085ab528 __asm__("d_09ce14d8");
extern const char name085ab528[] __asm__("s_0957a6fc");
extern const char file085ab528[] __asm__("s_0957a48c");
extern const char msgIllegal085ab528[] __asm__("s_0957a54c");
extern const char class085ab528[] __asm__("s_0957a580");
extern const char msgNotProc085ab528[] __asm__("s_0957a58c");
extern const char msgFmt085ab528[] __asm__("s_0957a500");
extern const char *const stateNames085ab528[] __asm__("d_0957a7a8");
class T085ab528 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_085aa554");
    void trans(int a, int b, int c) __asm__("FUN_085aa63c");
    void trigger() __asm__("FUN_085ab528");
};
void T085ab528::trigger()
{
    CHBTrace trace(&trace085ab528);
    trace.info(msgFmt085ab528, name085ab528);
    if (m_state == 11) {
        hbAssertFailed(170, file085ab528);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal085ab528, class085ab528, name085ab528);
        hbErrorMsg(173, file085ab528, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc085ab528, stateNames085ab528[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
