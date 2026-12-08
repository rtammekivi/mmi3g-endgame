/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN7CHBListI9R0869b2ccE6removeEii=0x0869b2cc _ZN7CHBListI9R086f3130E6removeEii=0x086f3130 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBList.h"
struct R0869b2cc {
    R0869b2cc &operator=(const R0869b2cc &e) __asm__("FUN_0869b248");
    char m_d[60];
};
template void CHBList<R0869b2cc>::remove(int first, int last);

#include "CHBList.h"
struct R086f3130 {
    R086f3130 &operator=(const R086f3130 &e) __asm__("FUN_086f3110");
    char m_d[12];
};
template void CHBList<R086f3130>::remove(int first, int last);
