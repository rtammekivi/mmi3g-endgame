/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo traceTrigger __asm__("d_09cfc71c");

struct FSMTimer {
    char m_0[20];
};

struct FSMTimerEvent {
    char m_0[20];
    FSMTimer *m_timer;
};

int timerEquals(FSMTimer *a, FSMTimer *b) __asm__("FUN_080949b0");
extern const char dispFile[] __asm__("s_09656800");
extern const char dispMsg[] __asm__("s_09656b90");

class FSMBase {
public:
    void onTimer(const FSMTimerEvent &ev) __asm__("FUN_0881bc28");
    void timerA() __asm__("FUN_0881bb38");
    void timerB() __asm__("FUN_0881ba48");

private:
    char m_0[172];
    FSMTimer m_ac;
    FSMTimer m_c0;
};

void FSMBase::onTimer(const FSMTimerEvent &ev)
{
    FSMTimer *t = ev.m_timer;
    if (timerEquals(t, &m_ac)) {
        timerA();
    } else if (timerEquals(t, &m_c0)) {
        timerB();
    } else {
        hbErrorMsg(3259, dispFile, dispMsg);
    }
}
