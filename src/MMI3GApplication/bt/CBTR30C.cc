/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R08922194E6removeEii=0x08922194 */
#include "CHBList.h"

struct R08922194 {
    R08922194 &operator=(const R08922194 &e) __asm__("FUN_08921bec");
    char m_d[20];
};

template void CHBList<R08922194>::remove(int first, int last);
