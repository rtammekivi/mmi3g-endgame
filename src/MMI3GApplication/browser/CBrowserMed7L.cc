/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file083ae7b0[] __asm__("s_094ece74");
extern const CHBTraceInfo trace083ae7b0 __asm__("d_09cd9984");
extern const char text083ae7b0[] __asm__("s_094ed774");

struct Browser7Sub4 {
    char m_0[40];
    void *m_40;
};

CHBString name083ae7b0(const int *a) __asm__("FUN_083ad404");
void use083ae7b0(void *o, const char *s) __asm__("FUN_083abf94");

class Browser7Ctrl2 {
public:
    void f083ae7b0(const int *a) __asm__("FUN_083ae7b0");
    void sub083ae7b0(int q) __asm__("FUN_083ae0a4");

private:
    char m_0[64];
    Browser7Sub4 m_64;
};

void Browser7Ctrl2::f083ae7b0(const int *a)
{
    CHBTrace trace(&trace083ae7b0);
    Browser7Sub4 *sub = (Browser7Sub4 *)((char *)this + 64);
    if (sub->m_40 == 0)
        hbAssertFailed(778, file083ae7b0);
    else {
        sub083ae7b0(a[4]);
        {
            CHBString s = name083ae7b0(a);
            trace.info(text083ae7b0, s.c_str());
        }
        {
            CHBString s = name083ae7b0(a);
            use083ae7b0(sub->m_40, s.c_str());
        }
    }
}
