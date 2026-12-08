/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

struct SssSink {
    void send(const CHBString &s) __asm__("FUN_089c9824");
};

extern const CHBTraceInfo traceSssSend __asm__("d_09d06018");
extern const char msgSssNotReady[] __asm__("s_096f33ec");
extern const char msgSssSend[] __asm__("s_096f3414");

class CSSSPresCtrl {
public:
    void send(const CHBString &s) __asm__("FUN_0897a9e8");
    void notReady(int v) __asm__("FUN_091afb30");

private:
    const int &state() const { return m_108; }
    char m_0[108];
    int m_108;
    char m_112[0xf8 - 112];
    SssSink *m_f8;
};

void CSSSPresCtrl::send(const CHBString &s)
{
    CHBTrace trace(&traceSssSend);
    if (state() != 1) {
        notReady(0);
        trace.error(msgSssNotReady);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(msgSssSend, s.c_str());
    m_f8->send(s);
}
