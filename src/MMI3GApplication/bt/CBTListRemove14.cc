/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R089890a8E6removeEii=0x089890a8 _ZN7CHBListI9R08989120E6removeEii=0x08989120 */
#include "CHBList.h"

struct R089890a8 {
    R089890a8 &operator=(const R089890a8 &e) __asm__("FUN_09075934");
    char m_d[24];
};

struct R08989120 {
    R08989120 &operator=(const R08989120 &e) __asm__("FUN_08988850");
    char m_d[8];
};

template void CHBList<R089890a8>::remove(int first, int last);
template void CHBList<R08989120>::remove(int first, int last);
