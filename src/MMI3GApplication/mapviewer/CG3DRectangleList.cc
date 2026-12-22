/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Z10hbListCopyI13CG3DRectangleEvPT_PKS1_i=0x08d0c10c _ZdaPv=0x0807e79c _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZN7CHBListI13CG3DRectangleE6insertEiiPKS0_=0x08d0c2d0 _ZN7CHBListI13CG3DRectangleE6removeEii=0x08d0badc _ZN7CHBListI13CG3DRectangleE6resizeEiRKS0_=0x08d0c218 _ZN7CHBListI13CG3DRectangleE7reserveEi=0x08d0c174 _Znaj=0x0807e760 */
#include "CG3DRectangleSet.h"

extern const char s_CGGRTextureAllocator_cpp[] __asm__("s_0982fca0");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, s_CGGRTextureAllocator_cpp);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CG3DRectangle>(CG3DRectangle *, const CG3DRectangle *, int);
template void CG3DRectangleList::insert(int index, int n, const CG3DRectangle *values);
template void CG3DRectangleList::resize(int n, const CG3DRectangle &fill);
template void CG3DRectangleList::remove(int first, int last);
