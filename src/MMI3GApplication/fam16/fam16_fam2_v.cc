/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN7CHBListI9R0868b82cE6removeEii=0x0868b82c _ZN7CHBListI9R086c8e30E6removeEii=0x086c8e30 _ZN7CHBListI9R087d8094E6removeEii=0x087d8094 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBList.h"
struct R0868b82c {
    R0868b82c &operator=(const R0868b82c &e) __asm__("FUN_0868b7f0");
    char m_d[20];
};
template void CHBList<R0868b82c>::remove(int first, int last);

#include "CHBList.h"
struct R086c8e30 {
    R086c8e30 &operator=(const R086c8e30 &e) __asm__("FUN_086c8e04");
    char m_d[20];
};
template void CHBList<R086c8e30>::remove(int first, int last);

#include "CHBList.h"
struct R087d8094 {
    R087d8094 &operator=(const R087d8094 &e) __asm__("FUN_087d7f50");
    char m_d[20];
};
template void CHBList<R087d8094>::remove(int first, int last);
