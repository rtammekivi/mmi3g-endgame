/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo tr080e7ed8 __asm__("d_09a6c95c");
extern const char *const names080e7ed8[] __asm__("d_093e5a0c");
extern const char s0080e7ed8[] __asm__("s_093e544c");
extern const char s1080e7ed8[] __asm__("s_093e5904");
extern const char file080e7ed8[] __asm__("s_093e5230");
extern const char f0080e7ed8[] __asm__("s_093e5300");
extern const char f1080e7ed8[] __asm__("s_093e5334");
extern const char u080e7ed8[] __asm__("s_093e5340");
class F080e7ed8 {
public:
    void trigger() __asm__("FUN_080e7ed8");
    int isInState(int s) __asm__("FUN_080e58e0");
    void transition(int p, int f, int t) __asm__("FUN_080e59f8");
    char m_pad[72];
    int m_state;
    int m_inAction;
};
void F080e7ed8::trigger()
{
    CHBTrace trace(&tr080e7ed8);
    trace.info(s0080e7ed8, s1080e7ed8);
    if (m_state == 12) {
        hbAssertFailed(493, file080e7ed8);
    } else if (m_inAction) {
        CHBFormatString msg(f0080e7ed8, f1080e7ed8, s1080e7ed8);
        hbErrorMsg(496, file080e7ed8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                transition(1, 3, 2);
            } else if (isInState(7)) {
                transition(1, 7, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u080e7ed8, names080e7ed8[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08401b18 __asm__("d_09cdb3e4");
extern const char *const names08401b18[] __asm__("d_09505ba8");
extern const char s008401b18[] __asm__("s_09505a4c");
extern const char s108401b18[] __asm__("s_09505a64");
extern const char file08401b18[] __asm__("s_09505808");
extern const char f008401b18[] __asm__("s_095058c0");
extern const char f108401b18[] __asm__("s_095058f4");
extern const char u08401b18[] __asm__("s_0950590c");
class F08401b18 {
public:
    void trigger() __asm__("FUN_08401b18");
    int isInState(int s) __asm__("FUN_08401024");
    void transition(int p, int f, int t) __asm__("FUN_084014f0");
    char m_pad[76];
    int m_state;
    int m_inAction;
};
void F08401b18::trigger()
{
    CHBTrace trace(&tr08401b18);
    trace.info(s008401b18, s108401b18);
    if (m_state == 9) {
        hbAssertFailed(666, file08401b18);
    } else if (m_inAction) {
        CHBFormatString msg(f008401b18, f108401b18, s108401b18);
        hbErrorMsg(669, file08401b18, msg.c_str());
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
                trace.info(u08401b18, names08401b18[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr085a2854 __asm__("d_09ce145c");
extern const char *const names085a2854[] __asm__("d_0957890c");
extern const char s0085a2854[] __asm__("s_09578768");
extern const char s1085a2854[] __asm__("s_095787b8");
extern const char file085a2854[] __asm__("s_095785f4");
extern const char f0085a2854[] __asm__("s_095786ac");
extern const char f1085a2854[] __asm__("s_095786e0");
extern const char u085a2854[] __asm__("s_095786f4");
class F085a2854 {
public:
    void trigger() __asm__("FUN_085a2854");
    int isInState(int s) __asm__("FUN_085a1dd0");
    void transition(int p, int f, int t) __asm__("FUN_085a2240");
    char m_pad[96];
    int m_state;
    int m_inAction;
};
void F085a2854::trigger()
{
    CHBTrace trace(&tr085a2854);
    trace.info(s0085a2854, s1085a2854);
    if (m_state == 14) {
        hbAssertFailed(196, file085a2854);
    } else if (m_inAction) {
        CHBFormatString msg(f0085a2854, f1085a2854, s1085a2854);
        hbErrorMsg(199, file085a2854, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(0, 2, 1);
            } else if (isInState(8)) {
                transition(0, 8, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(u085a2854, names085a2854[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}
