/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const CHBTraceInfo traceTrigger __asm__("d_09cfc71c");

struct FSMEvent {
    char m_0[20];
    int m_type;
};

class FSMBase {
public:
    void dispatch(const FSMEvent &ev) __asm__("FUN_0881b96c");
    void t0881b81c(const FSMEvent &ev) __asm__("FUN_0881b81c");
    void t0881b72c(const FSMEvent &ev) __asm__("FUN_0881b72c");
    void t0881b63c(const FSMEvent &ev) __asm__("FUN_0881b63c");
    void t0881b510(const FSMEvent &ev) __asm__("FUN_0881b510");
    void t0881b3e4(const FSMEvent &ev) __asm__("FUN_0881b3e4");
    void t0881b2b8(const FSMEvent &ev) __asm__("FUN_0881b2b8");
    void t0881b18c(const FSMEvent &ev) __asm__("FUN_0881b18c");
    void t0881b060(const FSMEvent &ev) __asm__("FUN_0881b060");
    void t0881aef8(const FSMEvent &ev) __asm__("FUN_0881aef8");
    void t0881ad24(const FSMEvent &ev) __asm__("FUN_0881ad24");
    void t0881ab54(const FSMEvent &ev) __asm__("FUN_0881ab54");
};

extern const char dispFile[] __asm__("s_09656800");
extern const char dispMsg[] __asm__("s_09656ad8");

void FSMBase::dispatch(const FSMEvent &ev)
{
    switch (ev.m_type) {
    case 0:
        t0881b81c(ev);
        break;
    case 1:
        t0881b72c(ev);
        break;
    case 2:
        t0881b63c(ev);
        break;
    case 3:
        t0881b510(ev);
        break;
    case 4:
        t0881b3e4(ev);
        break;
    case 5:
        t0881b2b8(ev);
        break;
    case 6:
        t0881b18c(ev);
        break;
    case 7:
        t0881b060(ev);
        break;
    case 8:
        t0881aef8(ev);
        break;
    case 9:
        t0881ad24(ev);
        break;
    case 10:
        t0881ab54(ev);
        break;
    default:
        hbErrorMsg(3315, dispFile, dispMsg);
        break;
    }
}
