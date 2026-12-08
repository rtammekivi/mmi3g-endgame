/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R08637818E6removeEii=0x08637818 _ZN7CHBListI9R0865b6c4E6removeEii=0x0865b6c4 _ZN7CHBListI9R086623e8E6removeEii=0x086623e8 */
#include "CHBList.h"

struct R08637818 {
    R08637818 &operator=(const R08637818 &e) __asm__("FUN_08609dd0");
    char m_d[12];
};

template void CHBList<R08637818>::remove(int first, int last);

struct R0865b6c4 {
    R0865b6c4 &operator=(const R0865b6c4 &e) __asm__("FUN_08648190");
    char m_d[80];
};

template void CHBList<R0865b6c4>::remove(int first, int last);

struct R086623e8 {
    R086623e8 &operator=(const R086623e8 &e) __asm__("FUN_0865c6d0");
    char m_d[24];
};

template void CHBList<R086623e8>::remove(int first, int last);

