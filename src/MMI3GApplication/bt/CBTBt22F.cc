/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089847e0 __asm__("d_09d06900");
extern const char msg089847e0[] __asm__("s_096f8f24");
extern char *gObj089847e0 __asm__("d_09a5045c");
struct O22F {
    char m_pad[0x8c];
    int m_8c;
    const int &get() const { return m_8c; }
};
O22F *obj089847e0(char *o) __asm__("FUN_089843f8");

int f089847e0() __asm__("FUN_089847e0");
int f089847e0()
{
    CHBTrace trace(&trace089847e0);
    if (trace.isEnabled(64))
        {
        O22F *o = obj089847e0(gObj089847e0);
        trace.debug(msg089847e0, o->get());
    }
    return 0;
}

void hbErrorMsg22F(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
int timerEq22F(void *a, void *b) __asm__("FUN_080949b0");
extern const char file08976b64[] __asm__("s_096f2930");
extern const char msg08976b64[] __asm__("s_096f2a74");

struct Ev22F {
    char m_0[20];
    void *m_timer;
};

class FSM22F {
public:
    void onTimer(const Ev22F &ev) __asm__("FUN_08976b64");
    void trigger() __asm__("FUN_08976a20");

private:
    char m_0[260];
    char m_104[1];
};

void FSM22F::onTimer(const Ev22F &ev)
{
    if (timerEq22F(ev.m_timer, m_104))
        trigger();
    else
        hbErrorMsg22F(2577, file08976b64, msg08976b64);
}
