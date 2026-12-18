/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace08317020 __asm__("d_09cd8b74");
extern const char name08317020[] __asm__("s_09487858");
extern const char file08317020[] __asm__("s_09487728");
extern const char msgIllegal08317020[] __asm__("s_094877d4");
extern const char class08317020[] __asm__("s_09487808");
extern const char msgNotProc08317020[] __asm__("s_09487818");
extern const char msgFmt08317020[] __asm__("s_094877a4");
extern const char *const stateNames08317020[] __asm__("d_09487914");
class T08317020 {
public:
    char m_0[56];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_083168bc");
    void trans(int a, int b, int c) __asm__("FUN_08316994");
    void trigger() __asm__("FUN_08317020");
};
void T08317020::trigger()
{
    CHBTrace trace(&trace08317020);
    trace.info(msgFmt08317020, name08317020);
    if (m_state == 11) {
        hbAssertFailed(585, file08317020);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08317020, class08317020, name08317020);
        hbErrorMsg(588, file08317020, msg.c_str());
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
                trace.info(msgNotProc08317020, stateNames08317020[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace083cb7f4 __asm__("d_09cd9e84");
extern const char name083cb7f4[] __asm__("s_094f64bc");
extern const char file083cb7f4[] __asm__("s_094f63b8");
extern const char msgIllegal083cb7f4[] __asm__("s_094f645c");
extern const char class083cb7f4[] __asm__("s_094f6490");
extern const char msgNotProc083cb7f4[] __asm__("s_094f64a0");
extern const char msgFmt083cb7f4[] __asm__("s_094f6434");
extern const char *const stateNames083cb7f4[] __asm__("d_094f6600");
class T083cb7f4 {
public:
    char m_0[52];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_083cb64c");
    void trans(int a, int b, int c) __asm__("FUN_083cb760");
    void trigger() __asm__("FUN_083cb7f4");
};
void T083cb7f4::trigger()
{
    CHBTrace trace(&trace083cb7f4);
    trace.info(msgFmt083cb7f4, name083cb7f4);
    if (m_state == 10) {
        hbAssertFailed(636, file083cb7f4);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083cb7f4, class083cb7f4, name083cb7f4);
        hbErrorMsg(639, file083cb7f4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(6)) {
                trans(5, 6, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083cb7f4, stateNames083cb7f4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace083cbbe0 __asm__("d_09cd9e84");
extern const char name083cbbe0[] __asm__("s_094f64fc");
extern const char file083cbbe0[] __asm__("s_094f63b8");
extern const char msgIllegal083cbbe0[] __asm__("s_094f645c");
extern const char class083cbbe0[] __asm__("s_094f6490");
extern const char msgNotProc083cbbe0[] __asm__("s_094f64a0");
extern const char msgFmt083cbbe0[] __asm__("s_094f6434");
extern const char *const stateNames083cbbe0[] __asm__("d_094f6600");
class T083cbbe0 {
public:
    char m_0[52];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_083cb64c");
    void trans(int a, int b, int c) __asm__("FUN_083cb760");
    void trigger() __asm__("FUN_083cbbe0");
};
void T083cbbe0::trigger()
{
    CHBTrace trace(&trace083cbbe0);
    trace.info(msgFmt083cbbe0, name083cbbe0);
    if (m_state == 10) {
        hbAssertFailed(415, file083cbbe0);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083cbbe0, class083cbbe0, name083cbbe0);
        hbErrorMsg(418, file083cbbe0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(7)) {
                trans(5, 7, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083cbbe0, stateNames083cbbe0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace083cbe6c __asm__("d_09cd9e84");
extern const char name083cbe6c[] __asm__("s_094f652c");
extern const char file083cbe6c[] __asm__("s_094f63b8");
extern const char msgIllegal083cbe6c[] __asm__("s_094f645c");
extern const char class083cbe6c[] __asm__("s_094f6490");
extern const char msgNotProc083cbe6c[] __asm__("s_094f64a0");
extern const char msgFmt083cbe6c[] __asm__("s_094f6434");
extern const char *const stateNames083cbe6c[] __asm__("d_094f6600");
class T083cbe6c {
public:
    char m_0[52];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_083cb64c");
    void trans(int a, int b, int c) __asm__("FUN_083cb760");
    void trigger() __asm__("FUN_083cbe6c");
};
void T083cbe6c::trigger()
{
    CHBTrace trace(&trace083cbe6c);
    trace.info(msgFmt083cbe6c, name083cbe6c);
    if (m_state == 10) {
        hbAssertFailed(262, file083cbe6c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083cbe6c, class083cbe6c, name083cbe6c);
        hbErrorMsg(265, file083cbe6c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083cbe6c, stateNames083cbe6c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace083cc0d0 __asm__("d_09cd9e84");
extern const char name083cc0d0[] __asm__("s_094f657c");
extern const char file083cc0d0[] __asm__("s_094f63b8");
extern const char msgIllegal083cc0d0[] __asm__("s_094f645c");
extern const char class083cc0d0[] __asm__("s_094f6490");
extern const char msgNotProc083cc0d0[] __asm__("s_094f64a0");
extern const char msgFmt083cc0d0[] __asm__("s_094f6434");
extern const char *const stateNames083cc0d0[] __asm__("d_094f6600");
class T083cc0d0 {
public:
    char m_0[52];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_083cb64c");
    void trans(int a, int b, int c) __asm__("FUN_083cb760");
    void trigger() __asm__("FUN_083cc0d0");
};
void T083cc0d0::trigger()
{
    CHBTrace trace(&trace083cc0d0);
    trace.info(msgFmt083cc0d0, name083cc0d0);
    if (m_state == 10) {
        hbAssertFailed(153, file083cc0d0);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083cc0d0, class083cc0d0, name083cc0d0);
        hbErrorMsg(156, file083cc0d0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(9)) {
                trans(0, 9, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083cc0d0, stateNames083cc0d0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
