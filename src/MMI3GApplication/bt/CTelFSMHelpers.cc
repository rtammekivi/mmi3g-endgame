/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#define S(x) ((const char *)(x))

extern const int parent0841a240[] __asm__("d_0950d660");
struct F0841a240 {
    bool isInState(int state) const __asm__("FUN_0841a240");
    char m_0[76];
    int m_state;
};
bool F0841a240::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 16; s = parent0841a240[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent08972b3c[] __asm__("d_096f1c48");
struct F08972b3c {
    bool isInState(int state) const __asm__("FUN_08972b3c");
    char m_0[48];
    int m_state;
};
bool F08972b3c::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 6; s = parent08972b3c[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent092184f0[] __asm__("d_099e4368");
struct F092184f0 {
    bool isInState(int state) const __asm__("FUN_092184f0");
    char m_0[84];
    int m_state;
};
bool F092184f0::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 15; s = parent092184f0[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent0921aa78[] __asm__("d_099e4e1c");
struct F0921aa78 {
    bool isInState(int state) const __asm__("FUN_0921aa78");
    char m_0[108];
    int m_state;
};
bool F0921aa78::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 17; s = parent0921aa78[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent0921d560[] __asm__("d_099e59a8");
struct F0921d560 {
    bool isInState(int state) const __asm__("FUN_0921d560");
    char m_0[164];
    int m_state;
};
bool F0921d560::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 31; s = parent0921d560[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent09221acc[] __asm__("d_099e7134");
struct F09221acc {
    bool isInState(int state) const __asm__("FUN_09221acc");
    char m_0[276];
    int m_state;
};
bool F09221acc::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 59; s = parent09221acc[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const CHBTraceInfo trace09218674 __asm__("d_09d834ac");
extern const char *const names09218674[] __asm__("d_099e4328");
extern const char fmt09218674[] __asm__("s_099e3e08");
class FSM09218674 {
public:
    void transition(int p, int f, int t) __asm__("FUN_09218674");
    void exitState(int s) __asm__("FUN_0921852c");
    void enterState(int s) __asm__("FUN_09218384");
private:
    char m_0[20];
    int m_active[8];
};
void FSM09218674::transition(int p, int f, int t)
{
    CHBTrace trace(&trace09218674);
    trace.info(fmt09218674, names09218674[f], names09218674[t], names09218674[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

void setFsm09218468(void *h, void *fsm) __asm__("FUN_09218318");
class I09218468 {
public:
    void init() __asm__("FUN_09218468");
    void enterState(int s) __asm__("FUN_09218384");
private:
    char m_0[16];
    void *m_handler;
    char m_20[64];
    int m_state;
    int m_inAction;
};
void I09218468::init()
{
    CHBTrace trace(&trace09218674);
    if (m_state != 15) {
        hbAssertFailed(0xab, S(0x99e3d98));
    } else {
        trace.info(S(0x99e3dd4));
        setFsm09218468(m_handler, this);
        m_inAction = 1;
        enterState(0);
        m_inAction = 0;
    }
}

extern const CHBTraceInfo trace0921a9f0 __asm__("d_09d834c8");
void setFsm0921a9f0(void *h, void *fsm) __asm__("FUN_0921a7a8");
class I0921a9f0 {
public:
    void init() __asm__("FUN_0921a9f0");
    void enterState(int s) __asm__("FUN_0921a838");
private:
    char m_0[32];
    void *m_handler;
    char m_36[72];
    int m_state;
    int m_inAction;
};
void I0921a9f0::init()
{
    CHBTrace trace(&trace0921a9f0);
    if (m_state != 17) {
        hbAssertFailed(0xaf, S(0x99e46b0));
    } else {
        trace.info(S(0x99e46e8));
        setFsm0921a9f0(m_handler, this);
        m_inAction = 1;
        enterState(0);
        m_inAction = 0;
    }
}

extern const CHBTraceInfo trace092211ac __asm__("d_09d834e4");
void setFsm092211ac(void *h, void *fsm) __asm__("FUN_0921d4f4");
class I092211ac {
public:
    void init() __asm__("FUN_092211ac");
    void enterState(int s) __asm__("FUN_0921e39c");
private:
    char m_0[32];
    void *m_handler;
    char m_36[128];
    int m_state;
    int m_inAction;
};
void I092211ac::init()
{
    CHBTrace trace(&trace092211ac);
    if (m_state != 31) {
        hbAssertFailed(0xe6, S(0x99e5248));
    } else {
        trace.info(S(0x99e5844));
        setFsm092211ac(m_handler, this);
        m_inAction = 1;
        enterState(0);
        m_inAction = 0;
    }
}

int isTimer0921dc64(void *ev, void *timer) __asm__("FUN_080949b0");
class P0921dc64 {
public:
    void processEvent(void *ev) __asm__("FUN_0921dc64");
    void onTimer() __asm__("FUN_0921db1c");
private:
    char m_0[0xac];
    int m_timer;
};
void P0921dc64::processEvent(void *ev)
{
    if (isTimer0921dc64(*(void **)((char *)ev + 20), &m_timer))
        onTimer();
    else
        hbErrorMsg(0xb01, S(0x99e5248), S(0x99e53a8));
}

int FUN_0897a6fc(int x) __asm__("FUN_0897a6fc");
int FUN_0897a6fc(int x)
{
    switch (x) {
    case 31:
    case 32:
    case 33:
    case 34:
    case 56:
    case 57:
    case 58:
    case 60:
        return 1;
    case 54:
    case 55:
    case 62:
    case 157:
    case 158:
        return 2;
    default:
        return 0;
    }
}
