/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R087d1760E6removeEii=0x087d1760 _ZN7CHBListI9R085de7f8E6removeEii=0x085de7f8 _ZN7CHBListI9R085de8a8E6removeEii=0x085de8a8 */
#include "CHBList.h"

struct R087d1760 {
    R087d1760 &operator=(const R087d1760 &e) __asm__("FUN_087d0220");
    char m_d[20];
};

struct R085de7f8 {
    R085de7f8 &operator=(const R085de7f8 &e) __asm__("FUN_085f7180");
    char m_d[8];
};

struct R085de8a8 {
    R085de8a8 &operator=(const R085de8a8 &e) __asm__("FUN_085f73e8");
    char m_d[8];
};

template void CHBList<R087d1760>::remove(int first, int last);
template void CHBList<R085de7f8>::remove(int first, int last);
template void CHBList<R085de8a8>::remove(int first, int last);
