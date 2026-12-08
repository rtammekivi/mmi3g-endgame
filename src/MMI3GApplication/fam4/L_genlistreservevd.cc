/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN9E08680564C1Ev=0x086df27c _Z10hbListCopyI9E08680564EvPT_PKS1_i=0x08648208 _ZN7CHBListI9E08680564E7reserveEi=0x08680564 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08680564 {
    E08680564();
    virtual ~E08680564();
    int m[19];
};

template <> void hbListCopy<E08680564>(E08680564 *dst, const E08680564 *src, int n);
template void CHBList<E08680564>::reserve(int n);

