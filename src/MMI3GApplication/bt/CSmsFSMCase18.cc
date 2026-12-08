/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0898a768 __asm__("d_09d06ad4");
extern const char msgA0898a768[] __asm__("s_096fd6f4");
extern const char msgB0898a768[] __asm__("s_096fd710");
void call0898a738(void *o) __asm__("FUN_0898a738");
void call08989204(void *o) __asm__("FUN_08989204");

class CSmsE {
public:
    void f0898a768(const int *p) __asm__("FUN_0898a768");

private:
    char m_0[0x1cc];
    char m_1cc[20];
    int m_1e0;
};

void CSmsE::f0898a768(const int *p)
{
    CHBTrace trace(&trace0898a768);
    trace.info(msgA0898a768, *p);
    m_1e0 = 0;
    if (*p == 5) {
        trace.info(msgB0898a768);
        call0898a738(m_1cc);
    } else {
        call08989204(this);
    }
}
