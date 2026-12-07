/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file083adc84[] __asm__("s_094ece74");
extern const CHBTraceInfo trace083adc84 __asm__("d_09cd9984");
extern const char textA083adc84[] __asm__("s_094ed270");
extern const char textB083adc84[] __asm__("s_094ecef4");
extern const char textC083adc84[] __asm__("s_094ecefc");
extern const char textD083adc84[] __asm__("s_094ed288");
void post083adc84(void *o) __asm__("FUN_083b3a04");

struct Browser7Sub3 {
    char m_0[60];
    char *m_60;
};

class Browser7Ctrl {
public:
    void f083adc84(const int *a) __asm__("FUN_083adc84");

private:
    char m_0[64];
    Browser7Sub3 m_64;
};

void Browser7Ctrl::f083adc84(const int *a)
{
    Browser7Sub3 *sub = &m_64;
    CHBTrace trace(&trace083adc84);
    if (sub->m_60 == 0) {
        hbAssertFailed(1704, file083adc84);
        return;
    }
    int v = a[3];
    trace.info(textA083adc84, v ? textB083adc84 : textC083adc84);
    int *p = (int *)(sub->m_60 + 244);
    if (p) {
        *p = v;
        post083adc84(sub->m_60);
    } else
        trace.warning(textD083adc84);
}
