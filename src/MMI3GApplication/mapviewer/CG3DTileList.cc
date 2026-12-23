/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Z10hbListCopyI8SG3DTileEvPT_PKS1_i=0x092f734c _ZN7CHBListI8SG3DTileE7reserveEi=0x092f7400 _ZN7CHBListI8SG3DTileE6resizeEiRKS0_=0x092f74d0 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CG3DRenderer.h"

extern const char fileCG3DRenderer[] __asm__("s_09a0a6d0");

template <class T> void hbListCopy(T *target, const T *source, int count)
{
    if ((target == 0 || source == 0 || count < 0) != 0) {
        hbAssertFailed(51, fileCG3DRenderer);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

template void CHBList<SG3DTile>::reserve(int n);
template void CHBList<SG3DTile>::resize(int n, const SG3DTile &fill);
