/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0881a85c __asm__("d_09cfc71c");
extern const char *const names0881a85c[] __asm__("s_096570c8");
extern const char fmt0881a85c[] __asm__("s_09656860");

class FSM0881a85c {
public:
    void transition(int p, int f, int t) __asm__("FUN_0881a85c");
    void exitState(int s) __asm__("FUN_0881a774");
    void enterState(int s) __asm__("FUN_0881a4d8");

private:
    char m_0[36];
    int m_active[8];
};

void FSM0881a85c::transition(int p, int f, int t)
{
    CHBTrace trace(&trace0881a85c);
    trace.info(fmt0881a85c, names0881a85c[f], names0881a85c[t], names0881a85c[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace08973180 __asm__("d_09d05f88");
extern const char *const names08973180[] __asm__("s_096f1c2c");
extern const char fmt08973180[] __asm__("s_096f19f4");

class FSM08973180 {
public:
    void transition(int p, int f, int t) __asm__("FUN_08973180");
    void exitState(int s) __asm__("FUN_08972b74");
    void enterState(int s) __asm__("FUN_089730cc");

private:
    char m_0[20];
    int m_active[8];
};

void FSM08973180::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08973180);
    trace.info(fmt08973180, names08973180[f], names08973180[t], names08973180[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace08974290 __asm__("d_09d05fa4");
extern const char *const names08974290[] __asm__("s_096f235c");
extern const char fmt08974290[] __asm__("s_096f1fa8");

class FSM08974290 {
public:
    void transition(int p, int f, int t) __asm__("FUN_08974290");
    void exitState(int s) __asm__("FUN_08973c14");
    void enterState(int s) __asm__("FUN_089740e8");

private:
    char m_0[20];
    int m_active[8];
};

void FSM08974290::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08974290);
    trace.info(fmt08974290, names08974290[f], names08974290[t], names08974290[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace08977014 __asm__("d_09d05fc0");
extern const char *const names08977014[] __asm__("s_096f2fec");
extern const char fmt08977014[] __asm__("s_096f2a4c");

class FSM08977014 {
public:
    void transition(int p, int f, int t) __asm__("FUN_08977014");
    void exitState(int s) __asm__("FUN_08976534");
    void enterState(int s) __asm__("FUN_08976c9c");

private:
    char m_0[36];
    int m_active[8];
};

void FSM08977014::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08977014);
    trace.info(fmt08977014, names08977014[f], names08977014[t], names08977014[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

