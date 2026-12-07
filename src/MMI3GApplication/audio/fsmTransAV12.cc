/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08350e54 __asm__("d_09cd8e70");
extern const char *const names08350e54[] __asm__("d_094914a8");
extern const char fmt08350e54[] __asm__("d_09490dcc");

class FSM08350e54 {
public:
    void transition(int p, int f, int t) __asm__("FUN_08350e54");
    void exitState(int s) __asm__("FUN_0834dabc");
    void enterState(int s) __asm__("FUN_08350d7c");

private:
    char m_0[36];
    int m_active[8];
};

void FSM08350e54::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08350e54);
    trace.info(fmt08350e54, names08350e54[f], names08350e54[t], names08350e54[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace083527ac __asm__("d_09cd8e8c");
extern const char *const names083527ac[] __asm__("d_09491bcc");
extern const char fmt083527ac[] __asm__("d_0949172c");

class FSM083527ac {
public:
    void transition(int p, int f, int t) __asm__("FUN_083527ac");
    void exitState(int s) __asm__("FUN_08351b98");
    void enterState(int s) __asm__("FUN_083526d4");

private:
    char m_0[36];
    int m_active[8];
};

void FSM083527ac::transition(int p, int f, int t)
{
    CHBTrace trace(&trace083527ac);
    trace.info(fmt083527ac, names083527ac[f], names083527ac[t], names083527ac[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace08354eac __asm__("d_09cd8ea8");
extern const char *const names08354eac[] __asm__("d_09491fe4");
extern const char fmt08354eac[] __asm__("d_09491d58");

class FSM08354eac {
public:
    void transition(int p, int f, int t) __asm__("FUN_08354eac");
    void exitState(int s) __asm__("FUN_08354e0c");
    void enterState(int s) __asm__("FUN_08354ccc");

private:
    char m_0[8];
    int m_active[8];
};

void FSM08354eac::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08354eac);
    trace.info(fmt08354eac, names08354eac[f], names08354eac[t], names08354eac[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace0835646c __asm__("d_09cd8ec0");
extern const char *const names0835646c[] __asm__("d_094922b8");
extern const char fmt0835646c[] __asm__("d_094920d4");

class FSM0835646c {
public:
    void transition(int p, int f, int t) __asm__("FUN_0835646c");
    void exitState(int s) __asm__("FUN_083563b8");
    void enterState(int s) __asm__("FUN_08356278");

private:
    char m_0[8];
    int m_active[8];
};

void FSM0835646c::transition(int p, int f, int t)
{
    CHBTrace trace(&trace0835646c);
    trace.info(fmt0835646c, names0835646c[f], names0835646c[t], names0835646c[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace08357170 __asm__("d_09cd8ed8");
extern const char *const names08357170[] __asm__("d_09492584");
extern const char fmt08357170[] __asm__("d_09492398");

class FSM08357170 {
public:
    void transition(int p, int f, int t) __asm__("FUN_08357170");
    void exitState(int s) __asm__("FUN_083570d0");
    void enterState(int s) __asm__("FUN_08356f90");

private:
    char m_0[8];
    int m_active[8];
};

void FSM08357170::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08357170);
    trace.info(fmt08357170, names08357170[f], names08357170[t], names08357170[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

extern const CHBTraceInfo trace08358108 __asm__("d_09cd8ef0");
extern const char *const names08358108[] __asm__("d_09492914");
extern const char fmt08358108[] __asm__("d_09492694");

class FSM08358108 {
public:
    void transition(int p, int f, int t) __asm__("FUN_08358108");
    void exitState(int s) __asm__("FUN_08358054");
    void enterState(int s) __asm__("FUN_08357f14");

private:
    char m_0[8];
    int m_active[8];
};

void FSM08358108::transition(int p, int f, int t)
{
    CHBTrace trace(&trace08358108);
    trace.info(fmt08358108, names08358108[f], names08358108[t], names08358108[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

