/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file083ad8c0[] __asm__("s_094ece74");
extern const CHBTraceInfo trace083ad8c0 __asm__("d_09cd9984");
extern const char textA083ad8c0[] __asm__("s_094ecf64");
extern const char textB083ad8c0[] __asm__("s_094ecf98");
extern const char textC083ad8c0[] __asm__("s_094ecfcc");
void post083ad8c0(void *o) __asm__("FUN_083b3a04");

struct Browser10Sub {
    char m_0[60];
    char *m_60;
};

class Browser10Ctrl {
public:
    void f083ad8c0(const int *a) __asm__("FUN_083ad8c0");

private:
    char m_0[64];
    Browser10Sub m_64;
};

void Browser10Ctrl::f083ad8c0(const int *a)
{

    CHBTrace trace(&trace083ad8c0);
    if (m_64.m_60 == 0) {
        hbAssertFailed(1259, file083ad8c0);
        return;
    }
    if (*(int *)(m_64.m_60 + 264) == 12) {
        int *p = (int *)(m_64.m_60 + 244);
        if (p) {
            trace.info(textA083ad8c0, a[3]);
            *p = a[3];
            post083ad8c0(m_64.m_60);
        } else
            trace.warning(textB083ad8c0);
    } else
        trace.warning(textC083ad8c0);
}
