/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace083563b8 __asm__("d_09cd8ecc");
extern const char *const names083563b8[] __asm__("d_094922b8");
extern const char fmt083563b8[] __asm__("s_094920c0");
extern const char file083563b8[] __asm__("s_09492078");
extern const char msg083563b8[] __asm__("s_09492090");

struct C083563b8 {
    void resetInitial(int state) __asm__("FUN_083563b8");
    char m_0[8];
    int m_initial[5];
};

void C083563b8::resetInitial(int state)
{
    CHBTrace trace(&trace083563b8);
    if (m_initial[state] != 5)
        resetInitial(m_initial[state]);
    trace.info(fmt083563b8, names083563b8[state]);
    switch (state) {
    case 0:
        m_initial[0] = 1;
        break;
    case 2:
        m_initial[2] = 3;
        break;
    case 5:
        hbErrorMsg(651, file083563b8, msg083563b8);
        break;
    }
}

extern const CHBTraceInfo trace08358054 __asm__("d_09cd8efc");
extern const char *const names08358054[] __asm__("d_09492914");
extern const char fmt08358054[] __asm__("s_09492680");
extern const char file08358054[] __asm__("s_09492648");
extern const char msg08358054[] __asm__("s_09492658");

struct C08358054 {
    void resetInitial(int state) __asm__("FUN_08358054");
    char m_0[8];
    int m_initial[9];
};

void C08358054::resetInitial(int state)
{
    CHBTrace trace(&trace08358054);
    if (m_initial[state] != 9)
        resetInitial(m_initial[state]);
    trace.info(fmt08358054, names08358054[state]);
    switch (state) {
    case 0:
        m_initial[0] = 8;
        break;
    case 1:
        m_initial[1] = 2;
        break;
    case 9:
        hbErrorMsg(1034, file08358054, msg08358054);
        break;
    }
}

extern const CHBTraceInfo trace08354e0c __asm__("d_09cd8eb4");
extern const char *const names08354e0c[] __asm__("d_09491fe4");
extern const char fmt08354e0c[] __asm__("s_09491d44");
extern const char file08354e0c[] __asm__("s_09491d0c");
extern const char msg08354e0c[] __asm__("s_09491d1c");

struct C08354e0c {
    void resetInitial(int state) __asm__("FUN_08354e0c");
    char m_0[8];
    int m_initial[3];
};

void C08354e0c::resetInitial(int state)
{
    CHBTrace trace(&trace08354e0c);
    if (m_initial[state] != 3)
        resetInitial(m_initial[state]);
    trace.info(fmt08354e0c, names08354e0c[state]);
    switch (state) {
    case 0:
        m_initial[0] = 1;
        break;
    case 3:
        hbErrorMsg(969, file08354e0c, msg08354e0c);
        break;
    }
}

extern const CHBTraceInfo trace083570d0 __asm__("d_09cd8ee4");
extern const char *const names083570d0[] __asm__("d_09492584");
extern const char fmt083570d0[] __asm__("s_09492384");
extern const char file083570d0[] __asm__("s_0949233c");
extern const char msg083570d0[] __asm__("s_09492354");

struct C083570d0 {
    void resetInitial(int state) __asm__("FUN_083570d0");
    char m_0[8];
    int m_initial[3];
};

void C083570d0::resetInitial(int state)
{
    CHBTrace trace(&trace083570d0);
    if (m_initial[state] != 3)
        resetInitial(m_initial[state]);
    trace.info(fmt083570d0, names083570d0[state]);
    switch (state) {
    case 0:
        m_initial[0] = 1;
        break;
    case 3:
        hbErrorMsg(710, file083570d0, msg083570d0);
        break;
    }
}
