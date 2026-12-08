/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN7CHBListI9E0869cb28E7reserveEi=0x0869cab4 _ZN7CHBListI9E0869cb28E6resizeEiRKS0_=0x0869cb28 _ZN7CHBListI9E086f6a30E7reserveEi=0x086f698c _ZN7CHBListI9E086f6a30E6resizeEiRKS0_=0x086f6a30 */
#include "CHBList.h"

struct E0869cb28 { long long v; };
template <> void CHBList<E0869cb28>::reserve(int n);
template void CHBList<E0869cb28>::resize(int n, const E0869cb28 &fill);

struct E086f6a30 {
    E086f6a30 &operator=(const E086f6a30 &e) __asm__("FUN_086f5f9c");
    char m_d[16];
};
template <> void CHBList<E086f6a30>::reserve(int n);
template void CHBList<E086f6a30>::resize(int n, const E086f6a30 &fill);
