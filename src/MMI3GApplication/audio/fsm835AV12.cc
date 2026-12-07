/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace083557b4 __asm__("d_09cd8ea8");
extern const char name083557b4[] __asm__("s_09491e94");
extern const char sA083557b4[] __asm__("s_09491ce0");
extern const char sB083557b4[] __asm__("s_09491ccc");
extern const char file083557b4[] __asm__("s_09491d0c");
extern const char msgIllegal083557b4[] __asm__("s_09491db4");
extern const char class083557b4[] __asm__("s_09491de8");
extern const char msgNotProc083557b4[] __asm__("s_09491df4");
extern const char msgAct083557b4[] __asm__("s_09491d58");
extern const char msgFmt083557b4[] __asm__("s_09491d80");
extern const char *const stateNames083557b4[] __asm__("d_09491fe4");

class T083557b4 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger(int p) __asm__("FUN_083557b4");
};

void T083557b4::trigger(int p)
{
    CHBTrace trace(&trace083557b4);
    trace.info(msgFmt083557b4, name083557b4);
    if (m_state == 3) {
        hbAssertFailed(481, file083557b4);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083557b4, class083557b4, name083557b4);
        hbErrorMsg(484, file083557b4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct083557b4, sA083557b4, sA083557b4, sB083557b4);
                (*(void (**)(char *, int))(*(char **)m_owner + 28))(m_owner, p);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083557b4, stateNames083557b4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355ca4 __asm__("d_09cd8ea8");
extern const char name08355ca4[] __asm__("s_09491f18");
extern const char sA08355ca4[] __asm__("s_09491ce0");
extern const char sB08355ca4[] __asm__("s_09491ccc");
extern const char file08355ca4[] __asm__("s_09491d0c");
extern const char msgIllegal08355ca4[] __asm__("s_09491db4");
extern const char class08355ca4[] __asm__("s_09491de8");
extern const char msgNotProc08355ca4[] __asm__("s_09491df4");
extern const char msgAct08355ca4[] __asm__("s_09491d58");
extern const char msgFmt08355ca4[] __asm__("s_09491d80");
extern const char *const stateNames08355ca4[] __asm__("d_09491fe4");

class T08355ca4 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger(int p) __asm__("FUN_08355ca4");
};

void T08355ca4::trigger(int p)
{
    CHBTrace trace(&trace08355ca4);
    trace.info(msgFmt08355ca4, name08355ca4);
    if (m_state == 3) {
        hbAssertFailed(273, file08355ca4);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355ca4, class08355ca4, name08355ca4);
        hbErrorMsg(276, file08355ca4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355ca4, sA08355ca4, sA08355ca4, sB08355ca4);
                (*(void (**)(char *, int))(*(char **)m_owner + 12))(m_owner, p);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355ca4, stateNames08355ca4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355de0 __asm__("d_09cd8ea8");
extern const char name08355de0[] __asm__("s_09491f40");
extern const char sA08355de0[] __asm__("s_09491ce0");
extern const char sB08355de0[] __asm__("s_09491ccc");
extern const char file08355de0[] __asm__("s_09491d0c");
extern const char msgIllegal08355de0[] __asm__("s_09491db4");
extern const char class08355de0[] __asm__("s_09491de8");
extern const char msgNotProc08355de0[] __asm__("s_09491df4");
extern const char msgAct08355de0[] __asm__("s_09491d58");
extern const char msgFmt08355de0[] __asm__("s_09491d80");
extern const char *const stateNames08355de0[] __asm__("d_09491fe4");

class T08355de0 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger(int p) __asm__("FUN_08355de0");
};

void T08355de0::trigger(int p)
{
    CHBTrace trace(&trace08355de0);
    trace.info(msgFmt08355de0, name08355de0);
    if (m_state == 3) {
        hbAssertFailed(221, file08355de0);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355de0, class08355de0, name08355de0);
        hbErrorMsg(224, file08355de0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355de0, sA08355de0, sA08355de0, sB08355de0);
                (*(void (**)(char *, int))(*(char **)m_owner + 8))(m_owner, p);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355de0, stateNames08355de0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08356988 __asm__("d_09cd8ec0");
extern const char name08356988[] __asm__("s_094921dc");
extern const char sA08356988[] __asm__("s_09492040");
extern const char sB08356988[] __asm__("s_0949202c");
extern const char file08356988[] __asm__("s_09492078");
extern const char msgIllegal08356988[] __asm__("s_09492140");
extern const char class08356988[] __asm__("s_09492174");
extern const char msgNotProc08356988[] __asm__("s_09492188");
extern const char msgAct08356988[] __asm__("s_094920d4");
extern const char msgFmt08356988[] __asm__("s_094920fc");
extern const char *const stateNames08356988[] __asm__("d_094922b8");

class T08356988 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[24];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08356380");
    void trigger() __asm__("FUN_08356988");
};

void T08356988::trigger()
{
    CHBTrace trace(&trace08356988);
    trace.info(msgFmt08356988, name08356988);
    if (m_state == 5) {
        hbAssertFailed(297, file08356988);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08356988, class08356988, name08356988);
        hbErrorMsg(300, file08356988, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(4)) {
                trace.info(msgAct08356988, sA08356988, sA08356988, sB08356988);
                (*(void (**)(char *))(*(char **)m_owner + 20))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08356988, stateNames08356988[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

