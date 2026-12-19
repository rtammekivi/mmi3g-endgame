/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo tr08401980 __asm__("d_09cdb3e4");
extern const char *const names08401980[] __asm__("d_09505ba8");
extern const char s008401980[] __asm__("s_095059c0");
extern const char s108401980[] __asm__("s_095059d8");
extern const char file08401980[] __asm__("s_09505808");
extern const char f008401980[] __asm__("s_095058c0");
extern const char f108401980[] __asm__("s_095058f4");
extern const char f208401980[] __asm__("s_095059e4");
extern const char u08401980[] __asm__("s_0950590c");
class F08401980 {
public:
    void trigger() __asm__("FUN_08401980");
    int isInState(int s) __asm__("FUN_08401024");
    void transition(int p, int f, int t) __asm__("FUN_084014f0");
    char m_pad[76];
    int m_state;
    int m_inAction;
};
void F08401980::trigger()
{
    CHBTrace trace(&tr08401980);
    trace.info(s008401980, s108401980);
    if (m_state == 9) {
        hbAssertFailed(1066, file08401980);
    } else if (m_inAction) {
        CHBFormatString msg(f008401980, f108401980, f208401980);
        hbErrorMsg(1069, file08401980, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(0, 2, 3);
            } else if (isInState(7)) {
                transition(0, 7, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u08401980, names08401980[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr085a22d4 __asm__("d_09ce145c");
extern const char *const names085a22d4[] __asm__("d_0957890c");
extern const char s0085a22d4[] __asm__("s_0957866c");
extern const char s1085a22d4[] __asm__("s_09578688");
extern const char file085a22d4[] __asm__("s_095785f4");
extern const char f0085a22d4[] __asm__("s_095786ac");
extern const char f1085a22d4[] __asm__("s_095786e0");
extern const char f2085a22d4[] __asm__("s_09578694");
extern const char u085a22d4[] __asm__("s_095786f4");
class F085a22d4 {
public:
    void trigger() __asm__("FUN_085a22d4");
    int isInState(int s) __asm__("FUN_085a1dd0");
    void transition(int p, int f, int t) __asm__("FUN_085a2240");
    char m_pad[96];
    int m_state;
    int m_inAction;
};
void F085a22d4::trigger()
{
    CHBTrace trace(&tr085a22d4);
    trace.info(s0085a22d4, s1085a22d4);
    if (m_state == 14) {
        hbAssertFailed(611, file085a22d4);
    } else if (m_inAction) {
        CHBFormatString msg(f0085a22d4, f1085a22d4, f2085a22d4);
        hbErrorMsg(614, file085a22d4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                transition(8, 13, 9);
            } else if (isInState(7)) {
                transition(2, 7, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u085a22d4, names085a22d4[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}
