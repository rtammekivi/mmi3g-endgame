/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file083ae14c[] __asm__("s_094ece74");
extern const CHBTraceInfo trace083ae14c __asm__("d_09cd9984");
extern const char textA083ae14c[] __asm__("s_094ed524");
extern const char textB083ae14c[] __asm__("s_094ed550");
extern const char textC083ae14c[] __asm__("s_094ed580");
void call083ae14c(void *o, int a, int b) __asm__("FUN_083ac27c");

struct Browser10Obj {
    char m_0[284];
    int m_284;
};

struct Browser10Sub2 {
    char m_0[40];
    char *m_40;
    char m_44[16];
    Browser10Obj *m_60;
};

class Browser10Ctrl2 {
public:
    void f083ae14c(const int *a) __asm__("FUN_083ae14c");
    void pre083ae14c(int v) __asm__("FUN_083ae0a4");

private:
    char m_0[64];
    Browser10Sub2 m_64;
};

void Browser10Ctrl2::f083ae14c(const int *a)
{
    CHBTrace trace(&trace083ae14c);
    if (m_64.m_40 == 0) {
        hbAssertFailed(2160, file083ae14c);
        goto fail;
    }
    if (m_64.m_60 == 0) {
        hbAssertFailed(2160, file083ae14c);
    fail:
        return;
    }
    pre083ae14c(a[3]);
    int v = m_64.m_60->m_284;
    if (v > 0) {
        trace.info(textA083ae14c, a[4], a[5]);
        if (a[4] == 0) {
            trace.warning(textB083ae14c);
            return;
        }
        call083ae14c(m_64.m_40, a[4], a[5]);
    } else
        trace.warning(textC083ae14c, v);
}
