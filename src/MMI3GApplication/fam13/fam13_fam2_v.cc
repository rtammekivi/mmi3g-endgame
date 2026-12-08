/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN7CHBListI9R087457b8E6removeEii=0x087457b8 _ZN7CHBListI9R0876f8b8E6removeEii=0x0876f8b8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBList.h"
struct R087457b8 {
    R087457b8 &operator=(const R087457b8 &e) __asm__("FUN_0874578c");
    char m_d[20];
};
template void CHBList<R087457b8>::remove(int first, int last);

#include "CHBList.h"
struct R0876f8b8 {
    R0876f8b8 &operator=(const R0876f8b8 &e) __asm__("FUN_0918c490");
    char m_d[56];
};
template void CHBList<R0876f8b8>::remove(int first, int last);
