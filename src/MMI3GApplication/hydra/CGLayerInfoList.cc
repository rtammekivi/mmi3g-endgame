/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN7CHBListI11CGLayerInfoEixEi=0x080b034c _Z10hbListCopyI11CGLayerInfoEvPT_PKS1_i=0x080b1240 _ZN7CHBListI11CGLayerInfoE7reserveEi=0x080b13e0 _ZN7CHBListI11CGLayerInfoE6resizeEiRKS0_=0x080b151c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CGLayerInfo.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileHydraServer[] __asm__("s_093dbdb0");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileHydraServer);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template CGLayerInfo &CHBList<CGLayerInfo>::operator[](int index);
template void hbListCopy<CGLayerInfo>(CGLayerInfo *dst, const CGLayerInfo *src, int n);
template void CHBList<CGLayerInfo>::reserve(int n);
template void CHBList<CGLayerInfo>::resize(int n, const CGLayerInfo &fill);
