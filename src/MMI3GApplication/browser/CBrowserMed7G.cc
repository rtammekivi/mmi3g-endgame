/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11Browser7TmpC1EPvPKiS2_S2_=0x083a5c14 _ZN11Browser7TmpD1Ev=0x083a5c4c */
#include "CHBTrace.h"

class Browser7Tmp {
public:
    Browser7Tmp(void *p, const int *a, const int *b, const int *c);
    ~Browser7Tmp();
    void run() __asm__("FUN_083ab6ac");

private:
    int m_[4];
};

extern const CHBTraceInfo trace083ab6cc __asm__("d_09cd9924");
extern const char text083ab6cc[] __asm__("s_094ec3f0");
extern const char textA083ab6cc[] __asm__("s_094ec268");
extern const char textB083ab6cc[] __asm__("s_094ec270");
void f083ab6cc(char *self, const int *a, const int *b, const int *c) __asm__("FUN_083ab6cc");

void f083ab6cc(char *self, const int *a, const int *b, const int *c)
{
    CHBTrace trace(&trace083ab6cc);
    trace.info(text083ab6cc, *a ? textA083ab6cc : textB083ab6cc, *b, *c);
    Browser7Tmp tmp(self + 16, a, b, c);
    tmp.run();
}
