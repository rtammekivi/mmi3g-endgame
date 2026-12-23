/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI19SGLandmarkPlacementEvPT_PKS1_i=0x092a3cc8 _ZN7CHBListI19SGLandmarkPlacementE7reserveEi=0x092a3d30 _ZN7CHBListI19SGLandmarkPlacementE6resizeEiRKS0_=0x092a3de0 _Z10hbListCopyI15SGLandmarkImageEvPT_PKS1_i=0x092a463c _ZN7CHBListI15SGLandmarkImageE7reserveEi=0x092a46ac _ZN7CHBListI15SGLandmarkImageE6resizeEiRKS0_=0x092a4764 _ZN7CHBListI19SGLandmarkPlacementE6insertEiiPKS0_=0x092a3e64 */
#include "CGLandmarkIconsStore.h"

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    if ((to == 0 || from == 0 || count < 0) != 0) {
        hbAssertFailed(51, iconsStoreFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template void hbListCopy<SGLandmarkPlacement>(SGLandmarkPlacement *to, const SGLandmarkPlacement *from, int count);
template void CHBList<SGLandmarkPlacement>::reserve(int count);
template void CHBList<SGLandmarkPlacement>::resize(int count, const SGLandmarkPlacement &fill);
template void hbListCopy<SGLandmarkImage>(SGLandmarkImage *to, const SGLandmarkImage *from, int count);
template void CHBList<SGLandmarkImage>::reserve(int count);
template void CHBList<SGLandmarkImage>::resize(int count, const SGLandmarkImage &fill);
template void CHBList<SGLandmarkPlacement>::insert(int index, int count, const SGLandmarkPlacement *values);
