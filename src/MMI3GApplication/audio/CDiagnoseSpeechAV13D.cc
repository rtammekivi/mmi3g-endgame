/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1WD1Ev=0x08609ae0 */
#include "CHBTrace.h"

struct W {
    ~W();
    char m_[12];
};

W make08623cd8() __asm__("FUN_08623cd8");
int kind08609b70(W *w) __asm__("FUN_08609b70");
int code08609e48(W *w, int z) __asm__("FUN_08609e48");
extern const short *const tab09a610f0 __asm__("d_09a610f0");
extern const CHBTraceInfo ti0860c630 __asm__("d_09ce3138");
int f0860c630() __asm__("FUN_0860c630");

int f0860c630()
{
    int r = 0;
    CHBTrace trace(&ti0860c630);
    W w = make08623cd8();
    if (kind08609b70(&w) == 4) {
        int c = code08609e48(&w, 0);
        int f = tab09a610f0[c] & 32;
        if (f)
            r = 1;
    }
    return r;
}
