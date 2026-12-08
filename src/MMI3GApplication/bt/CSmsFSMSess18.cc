/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace089711d0 __asm__("d_09d05da8");
extern const char msg089711d0[] __asm__("s_096f099c");
extern const CHBTraceInfo trace08984740 __asm__("d_09d0690c");
extern const char msgA08984740[] __asm__("s_096f8e8c");
extern const char msgB08984740[] __asm__("s_096f8ed8");
extern char objA08984740[] __asm__("d_09d066e0");
extern char objB08984740[] __asm__("d_09d064e4");
extern char *gObj08984740 __asm__("d_09a5045c");
void look08984740(char *a, char *b, int *v) __asm__("FUN_0807c07c");
void put08984740(char *o, int *v) __asm__("FUN_08984390");

struct Sess18 {
    char m_0[20];
    int m_14;
    CHBString m_18;
};

Sess18 *getSess18(void *self) __asm__("FUN_08970588");

class CSmsL {
public:
    void f089711d0(const CHBString &s) __asm__("FUN_089711d0");
    int f08984740() __asm__("FUN_08984740");
};

void CSmsL::f089711d0(const CHBString &s)
{
    CHBTrace trace(&trace089711d0);
    Sess18 *o = getSess18(this);
    if (o) {
        if (s != o->m_18) {
            if (trace.isEnabled(64))
                trace.debug(msg089711d0, o->m_18.c_str(), s.c_str());
            o->m_14 = 0;
            o->m_18 = s;
        }
    }
}

int CSmsL::f08984740()
{
    CHBTrace trace(&trace08984740);
    int v = 0;
    look08984740(objA08984740, objB08984740, &v);
    int w = v;
    if (w == 0) {
        trace.info(msgA08984740);
        int a = w;
        put08984740(gObj08984740 + 28, &a);
    } else {
        trace.info(msgB08984740);
        int b = 1;
        put08984740(gObj08984740 + 28, &b);
    }
    return 0;
}
