/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN7CGColorC2Ev=0x08cf92cc _ZN7CHBListI15SGBrunnelCornerEC1Ev=0x092da044 _Z10hbListCopyI15SGBrunnelCornerEvPT_PKS1_i=0x092db960 _ZN7CHBListI15SGBrunnelCornerE7reserveEi=0x092db9f0 _ZN7CHBListI15SGBrunnelCornerE6resizeEiRKS0_=0x092dbab8 _ZN7CHBListI15SGBrunnelCornerE6insertEiiPKS0_=0x092dbd58 _ZN7CHBListI12SGBrunnelKeyE7reserveEi=0x092df2f8 _ZN7CHBListI14SGBrunnelRouteED1Ev=0x092dc5f8 _ZN18CGBrunnelIndexListD1Ev=0x080728e0 _ZN19CGBrunnelHeightListD1Ev=0x08111b1c */
#include "CG3DBrunnelMgr.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCG3DBrunnelSegment[] __asm__("s_09a07ef4");

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    if ((to == 0 || from == 0 || count < 0) != 0) {
        hbAssertFailed(51, fileCG3DBrunnelSegment);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template <> void hbListCopy<SGBrunnelKey>(SGBrunnelKey *to, const SGBrunnelKey *from, int count) __asm__("FUN_092df27c");

template CHBList<SGBrunnelCorner>::CHBList();
template void hbListCopy<SGBrunnelCorner>(SGBrunnelCorner *to, const SGBrunnelCorner *from, int count);
template void CHBList<SGBrunnelCorner>::reserve(int count);
template void CHBList<SGBrunnelCorner>::resize(int count, const SGBrunnelCorner &fill);
template void CHBList<SGBrunnelCorner>::insert(int index, int count, const SGBrunnelCorner *values);
template void CHBList<SGBrunnelKey>::reserve(int count);
template CHBList<SGBrunnelRoute>::~CHBList();
