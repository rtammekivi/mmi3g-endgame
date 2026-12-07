/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R089065f0E6removeEii=0x089065f0 _ZN7CHBListI9R089c0ac4E6removeEii=0x089c0ac4 */
#include "CHBList.h"

struct R089065f0 {
    R089065f0 &operator=(const R089065f0 &e) __asm__("FUN_090791fc");
    char m_d[40];
};

struct R089c0ac4 {
    R089c0ac4 &operator=(const R089c0ac4 &e) __asm__("FUN_089c1b28");
    char m_d[60];
};

template void CHBList<R089065f0>::remove(int first, int last);
template void CHBList<R089c0ac4>::remove(int first, int last);
