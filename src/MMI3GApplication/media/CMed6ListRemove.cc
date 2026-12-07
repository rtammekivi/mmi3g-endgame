/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R08773e30E6removeEii=0x08773e30 _ZN7CHBListI9R0879ef0cE6removeEii=0x0879ef0c */
#include "CHBList.h"

struct R08773e30 {
    R08773e30 &operator=(const R08773e30 &e) __asm__("FUN_08771b14");
    char m_d[20];
};

struct R0879ef0c {
    R0879ef0c &operator=(const R0879ef0c &e) __asm__("FUN_0879ead8");
    char m_d[48];
};

template void CHBList<R08773e30>::remove(int first, int last);
template void CHBList<R0879ef0c>::remove(int first, int last);
