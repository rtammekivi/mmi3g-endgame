/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R0839e788E6removeEii=0x0839e788 */
#include "CHBList.h"

struct R0839e788 {
    R0839e788 &operator=(const R0839e788 &e) __asm__("FUN_0839e754");
    char m_d[16];
};

template void CHBList<R0839e788>::remove(int first, int last);
