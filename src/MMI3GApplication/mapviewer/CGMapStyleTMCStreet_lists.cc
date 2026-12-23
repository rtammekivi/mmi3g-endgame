/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI11CGMapVectorEvPT_PKS1_i=0x09276148 _ZN7CHBListI11CGMapVectorE7reserveEi=0x092761b0 _ZN7CHBListI11CGMapVectorEC1Ei=0x09276350 _ZN7CHBListI11CGMapVectorE6resizeEiRKS0_=0x09276550 _ZN7CHBListI11CGMapVectorE6insertEiiPKS0_=0x092765d0 */
#include "CHBList.h"
#include "CGMapVector.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char tmcStreetFile[] __asm__("s_099fcad4");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, tmcStreetFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CGMapVector>(CGMapVector *dst, const CGMapVector *src, int n);
template CHBList<CGMapVector>::CHBList(int capacity);
template void CHBList<CGMapVector>::reserve(int n);
template void CHBList<CGMapVector>::resize(int n, const CGMapVector &fill);
template void CHBList<CGMapVector>::insert(int index, int n, const CGMapVector *values);
