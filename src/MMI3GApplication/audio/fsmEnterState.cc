/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace08354ccc __asm__("d_09cd8eb4");
extern const char *const names08354ccc[] __asm__("d_09491fe4");
extern const char fmt08354ccc[] __asm__("s_09491cf8");
extern const char file08354ccc[] __asm__("s_09491d0c");
extern const char msg08354ccc[] __asm__("s_09491d1c");

struct C08354ccc {
    void enter(int state) __asm__("FUN_08354ccc");
    char m_0[8];
    int m_initial[4];
    int m_state;
};

void C08354ccc::enter(int state)
{
    CHBTrace trace(&trace08354ccc);
    trace.info(fmt08354ccc, names08354ccc[state]);
    if (state == 3)
        hbErrorMsg(919, file08354ccc, msg08354ccc);
    if (m_initial[state] == 3)
        m_state = state;
    else
        enter(m_initial[state]);
}

extern const CHBTraceInfo trace08356278 __asm__("d_09cd8ecc");
extern const char *const names08356278[] __asm__("d_094922b8");
extern const char fmt08356278[] __asm__("s_09492064");
extern const char file08356278[] __asm__("s_09492078");
extern const char msg08356278[] __asm__("s_09492090");

struct C08356278 {
    void enter(int state) __asm__("FUN_08356278");
    char m_0[8];
    int m_initial[6];
    int m_state;
};

void C08356278::enter(int state)
{
    CHBTrace trace(&trace08356278);
    trace.info(fmt08356278, names08356278[state]);
    if (state == 5)
        hbErrorMsg(593, file08356278, msg08356278);
    if (m_initial[state] == 5)
        m_state = state;
    else
        enter(m_initial[state]);
}

extern const CHBTraceInfo trace08356f90 __asm__("d_09cd8ee4");
extern const char *const names08356f90[] __asm__("d_09492584");
extern const char fmt08356f90[] __asm__("s_09492328");
extern const char file08356f90[] __asm__("s_0949233c");
extern const char msg08356f90[] __asm__("s_09492354");

struct C08356f90 {
    void enter(int state) __asm__("FUN_08356f90");
    char m_0[8];
    int m_initial[4];
    int m_state;
};

void C08356f90::enter(int state)
{
    CHBTrace trace(&trace08356f90);
    trace.info(fmt08356f90, names08356f90[state]);
    if (state == 3)
        hbErrorMsg(660, file08356f90, msg08356f90);
    if (m_initial[state] == 3)
        m_state = state;
    else
        enter(m_initial[state]);
}

extern const CHBTraceInfo trace08357f14 __asm__("d_09cd8efc");
extern const char *const names08357f14[] __asm__("d_09492914");
extern const char fmt08357f14[] __asm__("s_09492634");
extern const char file08357f14[] __asm__("s_09492648");
extern const char msg08357f14[] __asm__("s_09492658");

struct C08357f14 {
    void enter(int state) __asm__("FUN_08357f14");
    char m_0[8];
    int m_initial[10];
    int m_state;
};

void C08357f14::enter(int state)
{
    CHBTrace trace(&trace08357f14);
    trace.info(fmt08357f14, names08357f14[state]);
    if (state == 9)
        hbErrorMsg(964, file08357f14, msg08357f14);
    if (m_initial[state] == 9)
        m_state = state;
    else
        enter(m_initial[state]);
}
