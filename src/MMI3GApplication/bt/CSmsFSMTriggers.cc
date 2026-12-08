/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo traceTrigger __asm__("d_09d05fc0");

class FSMBase {
public:
    void trigger089770a8() __asm__("FUN_089770a8");
    void trigger089771d4() __asm__("FUN_089771d4");
    void trigger08977300() __asm__("FUN_08977300");
    void trigger0897742c() __asm__("FUN_0897742c");
    void trigger08977558() __asm__("FUN_08977558");
    void trigger08977684() __asm__("FUN_08977684");
    void trigger089777b0() __asm__("FUN_089777b0");
    void trigger089778dc() __asm__("FUN_089778dc");
    void trigger08977a08() __asm__("FUN_08977a08");
    void trigger08977b34() __asm__("FUN_08977b34");
    void trigger08977c60() __asm__("FUN_08977c60");
    void trigger08977d8c() __asm__("FUN_08977d8c");
    void trigger08977eb8() __asm__("FUN_08977eb8");
    void trigger089781a4() __asm__("FUN_089781a4");
    void trigger08978418() __asm__("FUN_08978418");
    void trigger08978544() __asm__("FUN_08978544");
    void trigger08978670() __asm__("FUN_08978670");
    void trigger0897879c() __asm__("FUN_0897879c");
    void trigger089788c4() __asm__("FUN_089788c4");
    void trigger089789ec() __asm__("FUN_089789ec");
    void trigger08978f88() __asm__("FUN_08978f88");
    void trigger089790b0() __asm__("FUN_089790b0");
    void trigger089791d8() __asm__("FUN_089791d8");
    void trigger08979300() __asm__("FUN_08979300");
    void trigger08979428() __asm__("FUN_08979428");
    int isInState(int s) __asm__("FUN_089764d8");
    void transition(int p, int f, int t) __asm__("FUN_08977014");

private:
    char m_0[0xfc];
    int m_state;
    int m_inAction;
};

extern const char msgFmt089770a8[] __asm__("s_096f2968");
extern const char nameA089770a8[] __asm__("s_096f2ad4");
extern const char nameB089770a8[] __asm__("s_096f2adc");
extern const char file089770a8[] __asm__("s_096f2930");
extern const char msgIllegal089770a8[] __asm__("s_096f29a4");
extern const char class089770a8[] __asm__("s_096f29d8");
extern const char msgNotProc089770a8[] __asm__("s_096f29e8");
extern const char msgFmt089771d4[] __asm__("s_096f2968");
extern const char nameA089771d4[] __asm__("s_096f2af0");
extern const char nameB089771d4[] __asm__("s_096f2af8");
extern const char file089771d4[] __asm__("s_096f2930");
extern const char msgIllegal089771d4[] __asm__("s_096f29a4");
extern const char class089771d4[] __asm__("s_096f29d8");
extern const char msgNotProc089771d4[] __asm__("s_096f29e8");
extern const char msgFmt08977300[] __asm__("s_096f2968");
extern const char nameA08977300[] __asm__("s_096f2b0c");
extern const char nameB08977300[] __asm__("s_096f2b18");
extern const char file08977300[] __asm__("s_096f2930");
extern const char msgIllegal08977300[] __asm__("s_096f29a4");
extern const char class08977300[] __asm__("s_096f29d8");
extern const char msgNotProc08977300[] __asm__("s_096f29e8");
extern const char msgFmt0897742c[] __asm__("s_096f2968");
extern const char nameA0897742c[] __asm__("s_096f2b30");
extern const char nameB0897742c[] __asm__("s_096f2b40");
extern const char file0897742c[] __asm__("s_096f2930");
extern const char msgIllegal0897742c[] __asm__("s_096f29a4");
extern const char class0897742c[] __asm__("s_096f29d8");
extern const char msgNotProc0897742c[] __asm__("s_096f29e8");
extern const char msgFmt08977558[] __asm__("s_096f2968");
extern const char nameA08977558[] __asm__("s_096f2b5c");
extern const char nameB08977558[] __asm__("s_096f2b68");
extern const char file08977558[] __asm__("s_096f2930");
extern const char msgIllegal08977558[] __asm__("s_096f29a4");
extern const char class08977558[] __asm__("s_096f29d8");
extern const char msgNotProc08977558[] __asm__("s_096f29e8");
extern const char msgFmt08977684[] __asm__("s_096f2968");
extern const char nameA08977684[] __asm__("s_096f2b80");
extern const char nameB08977684[] __asm__("s_096f2b8c");
extern const char file08977684[] __asm__("s_096f2930");
extern const char msgIllegal08977684[] __asm__("s_096f29a4");
extern const char class08977684[] __asm__("s_096f29d8");
extern const char msgNotProc08977684[] __asm__("s_096f29e8");
extern const char msgFmt089777b0[] __asm__("s_096f2968");
extern const char nameA089777b0[] __asm__("s_096f2ba0");
extern const char nameB089777b0[] __asm__("s_096f2bac");
extern const char file089777b0[] __asm__("s_096f2930");
extern const char msgIllegal089777b0[] __asm__("s_096f29a4");
extern const char class089777b0[] __asm__("s_096f29d8");
extern const char msgNotProc089777b0[] __asm__("s_096f29e8");
extern const char msgFmt089778dc[] __asm__("s_096f2968");
extern const char nameA089778dc[] __asm__("s_096f2bc4");
extern const char nameB089778dc[] __asm__("s_096f2bd0");
extern const char file089778dc[] __asm__("s_096f2930");
extern const char msgIllegal089778dc[] __asm__("s_096f29a4");
extern const char class089778dc[] __asm__("s_096f29d8");
extern const char msgNotProc089778dc[] __asm__("s_096f29e8");
extern const char msgFmt08977a08[] __asm__("s_096f2968");
extern const char nameA08977a08[] __asm__("s_096f2be4");
extern const char nameB08977a08[] __asm__("s_096f2bec");
extern const char file08977a08[] __asm__("s_096f2930");
extern const char msgIllegal08977a08[] __asm__("s_096f29a4");
extern const char class08977a08[] __asm__("s_096f29d8");
extern const char msgNotProc08977a08[] __asm__("s_096f29e8");
extern const char msgFmt08977b34[] __asm__("s_096f2968");
extern const char nameA08977b34[] __asm__("s_096f2c00");
extern const char nameB08977b34[] __asm__("s_096f2c0c");
extern const char file08977b34[] __asm__("s_096f2930");
extern const char msgIllegal08977b34[] __asm__("s_096f29a4");
extern const char class08977b34[] __asm__("s_096f29d8");
extern const char msgNotProc08977b34[] __asm__("s_096f29e8");
extern const char msgFmt08977c60[] __asm__("s_096f2968");
extern const char nameA08977c60[] __asm__("s_096f2c20");
extern const char nameB08977c60[] __asm__("s_096f2c2c");
extern const char file08977c60[] __asm__("s_096f2930");
extern const char msgIllegal08977c60[] __asm__("s_096f29a4");
extern const char class08977c60[] __asm__("s_096f29d8");
extern const char msgNotProc08977c60[] __asm__("s_096f29e8");
extern const char msgFmt08977d8c[] __asm__("s_096f2968");
extern const char nameA08977d8c[] __asm__("s_096f2c44");
extern const char nameB08977d8c[] __asm__("s_096f2c58");
extern const char file08977d8c[] __asm__("s_096f2930");
extern const char msgIllegal08977d8c[] __asm__("s_096f29a4");
extern const char class08977d8c[] __asm__("s_096f29d8");
extern const char msgNotProc08977d8c[] __asm__("s_096f29e8");
extern const char msgFmt08977eb8[] __asm__("s_096f2968");
extern const char nameA08977eb8[] __asm__("s_096f2c78");
extern const char nameB08977eb8[] __asm__("s_096f2c88");
extern const char file08977eb8[] __asm__("s_096f2930");
extern const char msgIllegal08977eb8[] __asm__("s_096f29a4");
extern const char class08977eb8[] __asm__("s_096f29d8");
extern const char msgNotProc08977eb8[] __asm__("s_096f29e8");
extern const char msgFmt089781a4[] __asm__("s_096f2968");
extern const char nameA089781a4[] __asm__("s_096f2cc8");
extern const char nameB089781a4[] __asm__("s_096f2cd4");
extern const char file089781a4[] __asm__("s_096f2930");
extern const char msgIllegal089781a4[] __asm__("s_096f29a4");
extern const char class089781a4[] __asm__("s_096f29d8");
extern const char msgNotProc089781a4[] __asm__("s_096f29e8");
extern const char msgFmt08978418[] __asm__("s_096f2968");
extern const char nameA08978418[] __asm__("s_096f2d08");
extern const char nameB08978418[] __asm__("s_096f2d14");
extern const char file08978418[] __asm__("s_096f2930");
extern const char msgIllegal08978418[] __asm__("s_096f29a4");
extern const char class08978418[] __asm__("s_096f29d8");
extern const char msgNotProc08978418[] __asm__("s_096f29e8");
extern const char msgFmt08978544[] __asm__("s_096f2968");
extern const char nameA08978544[] __asm__("s_096f2d2c");
extern const char nameB08978544[] __asm__("s_096f2d38");
extern const char file08978544[] __asm__("s_096f2930");
extern const char msgIllegal08978544[] __asm__("s_096f29a4");
extern const char class08978544[] __asm__("s_096f29d8");
extern const char msgNotProc08978544[] __asm__("s_096f29e8");
extern const char msgFmt08978670[] __asm__("s_096f2968");
extern const char nameA08978670[] __asm__("s_096f2d4c");
extern const char nameB08978670[] __asm__("s_096f2d58");
extern const char file08978670[] __asm__("s_096f2930");
extern const char msgIllegal08978670[] __asm__("s_096f29a4");
extern const char class08978670[] __asm__("s_096f29d8");
extern const char msgNotProc08978670[] __asm__("s_096f29e8");
extern const char msgFmt0897879c[] __asm__("s_096f2d6c");
extern const char nameA0897879c[] __asm__("s_096f2d84");
extern const char nameB0897879c[] __asm__("s_096f2d84");
extern const char file0897879c[] __asm__("s_096f2930");
extern const char msgIllegal0897879c[] __asm__("s_096f29a4");
extern const char class0897879c[] __asm__("s_096f29d8");
extern const char msgNotProc0897879c[] __asm__("s_096f29e8");
extern const char msgFmt089788c4[] __asm__("s_096f2d6c");
extern const char nameA089788c4[] __asm__("s_096f2d90");
extern const char nameB089788c4[] __asm__("s_096f2d90");
extern const char file089788c4[] __asm__("s_096f2930");
extern const char msgIllegal089788c4[] __asm__("s_096f29a4");
extern const char class089788c4[] __asm__("s_096f29d8");
extern const char msgNotProc089788c4[] __asm__("s_096f29e8");
extern const char msgFmt089789ec[] __asm__("s_096f2d6c");
extern const char nameA089789ec[] __asm__("s_096f2da4");
extern const char nameB089789ec[] __asm__("s_096f2da4");
extern const char file089789ec[] __asm__("s_096f2930");
extern const char msgIllegal089789ec[] __asm__("s_096f29a4");
extern const char class089789ec[] __asm__("s_096f29d8");
extern const char msgNotProc089789ec[] __asm__("s_096f29e8");
extern const char msgFmt08978f88[] __asm__("s_096f2d6c");
extern const char nameA08978f88[] __asm__("s_096f2df4");
extern const char nameB08978f88[] __asm__("s_096f2df4");
extern const char file08978f88[] __asm__("s_096f2930");
extern const char msgIllegal08978f88[] __asm__("s_096f29a4");
extern const char class08978f88[] __asm__("s_096f29d8");
extern const char msgNotProc08978f88[] __asm__("s_096f29e8");
extern const char msgFmt089790b0[] __asm__("s_096f2d6c");
extern const char nameA089790b0[] __asm__("s_096f2e04");
extern const char nameB089790b0[] __asm__("s_096f2e04");
extern const char file089790b0[] __asm__("s_096f2930");
extern const char msgIllegal089790b0[] __asm__("s_096f29a4");
extern const char class089790b0[] __asm__("s_096f29d8");
extern const char msgNotProc089790b0[] __asm__("s_096f29e8");
extern const char msgFmt089791d8[] __asm__("s_096f2d6c");
extern const char nameA089791d8[] __asm__("s_096f2e18");
extern const char nameB089791d8[] __asm__("s_096f2e18");
extern const char file089791d8[] __asm__("s_096f2930");
extern const char msgIllegal089791d8[] __asm__("s_096f29a4");
extern const char class089791d8[] __asm__("s_096f29d8");
extern const char msgNotProc089791d8[] __asm__("s_096f29e8");
extern const char msgFmt08979300[] __asm__("s_096f2d6c");
extern const char nameA08979300[] __asm__("s_096f2e30");
extern const char nameB08979300[] __asm__("s_096f2e30");
extern const char file08979300[] __asm__("s_096f2930");
extern const char msgIllegal08979300[] __asm__("s_096f29a4");
extern const char class08979300[] __asm__("s_096f29d8");
extern const char msgNotProc08979300[] __asm__("s_096f29e8");
extern const char msgFmt08979428[] __asm__("s_096f2d6c");
extern const char nameA08979428[] __asm__("s_096f2e50");
extern const char nameB08979428[] __asm__("s_096f2e50");
extern const char file08979428[] __asm__("s_096f2930");
extern const char msgIllegal08979428[] __asm__("s_096f29a4");
extern const char class08979428[] __asm__("s_096f29d8");
extern const char msgNotProc08979428[] __asm__("s_096f29e8");

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089770a8()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089770a8, nameA089770a8);
    if (m_state == 53) {
        hbAssertFailed(2524, file089770a8);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089770a8, class089770a8, nameB089770a8);
        hbErrorMsg(2527, file089770a8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(50)) {
                transition(0, 50, 52);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089770a8, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089771d4()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089771d4, nameA089771d4);
    if (m_state == 53) {
        hbAssertFailed(2476, file089771d4);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089771d4, class089771d4, nameB089771d4);
        hbErrorMsg(2479, file089771d4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 45);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089771d4, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977300()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977300, nameA08977300);
    if (m_state == 53) {
        hbAssertFailed(2428, file08977300);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977300, class08977300, nameB08977300);
        hbErrorMsg(2431, file08977300, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 39);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977300, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger0897742c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0897742c, nameA0897742c);
    if (m_state == 53) {
        hbAssertFailed(2380, file0897742c);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal0897742c, class0897742c, nameB0897742c);
        hbErrorMsg(2383, file0897742c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(37)) {
                transition(35, 37, 38);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0897742c, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977558()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977558, nameA08977558);
    if (m_state == 53) {
        hbAssertFailed(2332, file08977558);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977558, class08977558, nameB08977558);
        hbErrorMsg(2335, file08977558, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(37)) {
                transition(35, 37, 36);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977558, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977684()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977684, nameA08977684);
    if (m_state == 53) {
        hbAssertFailed(2284, file08977684);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977684, class08977684, nameB08977684);
        hbErrorMsg(2287, file08977684, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 35);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977684, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089777b0()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089777b0, nameA089777b0);
    if (m_state == 53) {
        hbAssertFailed(2236, file089777b0);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089777b0, class089777b0, nameB089777b0);
        hbErrorMsg(2239, file089777b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(31)) {
                transition(28, 31, 34);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089777b0, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089778dc()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089778dc, nameA089778dc);
    if (m_state == 53) {
        hbAssertFailed(2188, file089778dc);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089778dc, class089778dc, nameB089778dc);
        hbErrorMsg(2191, file089778dc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(31)) {
                transition(28, 31, 32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089778dc, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977a08()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977a08, nameA08977a08);
    if (m_state == 53) {
        hbAssertFailed(2140, file08977a08);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977a08, class08977a08, nameB08977a08);
        hbErrorMsg(2143, file08977a08, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 28);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977a08, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977b34()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977b34, nameA08977b34);
    if (m_state == 53) {
        hbAssertFailed(2092, file08977b34);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977b34, class08977b34, nameB08977b34);
        hbErrorMsg(2095, file08977b34, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 23);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977b34, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977c60()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977c60, nameA08977c60);
    if (m_state == 53) {
        hbAssertFailed(2044, file08977c60);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977c60, class08977c60, nameB08977c60);
        hbErrorMsg(2047, file08977c60, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 19);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977c60, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977d8c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977d8c, nameA08977d8c);
    if (m_state == 53) {
        hbAssertFailed(1996, file08977d8c);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977d8c, class08977d8c, nameB08977d8c);
        hbErrorMsg(1999, file08977d8c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(49)) {
                transition(3, 49, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977d8c, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08977eb8()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08977eb8, nameA08977eb8);
    if (m_state == 53) {
        hbAssertFailed(1880, file08977eb8);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08977eb8, class08977eb8, nameB08977eb8);
        hbErrorMsg(1883, file08977eb8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 18);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08977eb8, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089781a4()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089781a4, nameA089781a4);
    if (m_state == 53) {
        hbAssertFailed(1718, file089781a4);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089781a4, class089781a4, nameB089781a4);
        hbErrorMsg(1721, file089781a4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(9)) {
                transition(8, 9, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089781a4, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08978418()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08978418, nameA08978418);
    if (m_state == 53) {
        hbAssertFailed(1547, file08978418);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08978418, class08978418, nameB08978418);
        hbErrorMsg(1550, file08978418, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                transition(3, 4, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08978418, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08978544()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08978544, nameA08978544);
    if (m_state == 53) {
        hbAssertFailed(1499, file08978544);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08978544, class08978544, nameB08978544);
        hbErrorMsg(1502, file08978544, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(8)) {
                transition(3, 8, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08978544, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08978670()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08978670, nameA08978670);
    if (m_state == 53) {
        hbAssertFailed(1414, file08978670);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08978670, class08978670, nameB08978670);
        hbErrorMsg(1417, file08978670, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(7)) {
                transition(3, 7, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08978670, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger0897879c()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt0897879c, nameA0897879c);
    if (m_state == 53) {
        hbAssertFailed(1314, file0897879c);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal0897879c, class0897879c, nameB0897879c);
        hbErrorMsg(1317, file0897879c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(50)) {
                transition(0, 50, 52);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0897879c, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089788c4()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089788c4, nameA089788c4);
    if (m_state == 53) {
        hbAssertFailed(1133, file089788c4);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089788c4, class089788c4, nameB089788c4);
        hbErrorMsg(1136, file089788c4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(36)) {
                transition(35, 36, 37);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089788c4, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089789ec()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089789ec, nameA089789ec);
    if (m_state == 53) {
        hbAssertFailed(1085, file089789ec);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089789ec, class089789ec, nameB089789ec);
        hbErrorMsg(1088, file089789ec, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(30)) {
                transition(28, 30, 31);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089789ec, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08978f88()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08978f88, nameA08978f88);
    if (m_state == 53) {
        hbAssertFailed(783, file08978f88);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08978f88, class08978f88, nameB08978f88);
        hbErrorMsg(786, file08978f88, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(13)) {
                transition(10, 13, 12);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08978f88, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089790b0()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089790b0, nameA089790b0);
    if (m_state == 53) {
        hbAssertFailed(735, file089790b0);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089790b0, class089790b0, nameB089790b0);
        hbErrorMsg(738, file089790b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(11)) {
                transition(10, 11, 13);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089790b0, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger089791d8()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt089791d8, nameA089791d8);
    if (m_state == 53) {
        hbAssertFailed(687, file089791d8);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal089791d8, class089791d8, nameB089791d8);
        hbErrorMsg(690, file089791d8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(15)) {
                transition(10, 15, 11);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc089791d8, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08979300()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08979300, nameA08979300);
    if (m_state == 53) {
        hbAssertFailed(639, file08979300);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08979300, class08979300, nameB08979300);
        hbErrorMsg(642, file08979300, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(16)) {
                transition(10, 16, 15);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08979300, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const char *const stateNames[] __asm__("d_096f2fec");
void FSMBase::trigger08979428()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt08979428, nameA08979428);
    if (m_state == 53) {
        hbAssertFailed(348, file08979428);
    } else if (m_inAction) {
        CHBFormatString msg(msgIllegal08979428, class08979428, nameB08979428);
        hbErrorMsg(351, file08979428, msg.c_str());
    } else {
        bool done = false;
        do {
            m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                transition(0, 1, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08979428, stateNames[m_state]);
            m_inAction = 0;
            done = true;
        } while (!done);
    }
}
