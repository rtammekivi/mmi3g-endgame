/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI15SGBrunnelVertexEC1Ev=0x092a6180 _ZN7CHBListI16SGBrunnelSegmentEC1Ev=0x092a61e8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN13CGBrunnelTileC1Ev=0x0925a5d0 _ZN13CGBrunnelTileD1Ev=0x0925a654 _ZN7CHBListI15SGBrunnelVertexE7reserveEi=0x092a6fdc _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexEaSERKS1_=0x092a6e60 _Z10hbListCopyI16SGBrunnelSegmentEvPT_PKS1_i=0x092a8790 _ZN7CHBListI16SGBrunnelSegmentE7reserveEi=0x092a8ef0 _ZN7CHBListI16SGBrunnelSegmentE6resizeEiRKS0_=0x092a8fdc _ZN7CHBListI16SGBrunnelSegmentE6removeEii=0x092a70f8 _Z10hbListCopyI14SGBrunnelRouteEvPT_PKS1_i=0x092a7794 _Z10hbListCopyI14SGBrunnelStripEvPT_PKS1_i=0x092a7a30 _ZN7CHBListI14SGBrunnelStripED1Ev=0x092a6348 _ZN7CHBListI14SGBrunnelRouteE7reserveEi=0x092a7858 _ZN7CHBListI14SGBrunnelRouteE6resizeEiRKS0_=0x092a7974 _ZN19CGBrunnelVertexListD1Ev=0x092a0054 _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 _ZN19SGBrunnelNamingHintC1Ev=0x093c5544 _ZN18CGBrunnelIndexListC1Ev=0x08099b5c _ZN18CGBrunnelIndexListD1Ev=0x080728e0 _ZN19CGBrunnelHeightListC1Ev=0x081231d0 _ZN19CGBrunnelHeightListD1Ev=0x08111b1c _ZN19CGBrunnelVertexListC1Ev=0x092a6180 _ZN7CHBListI14SGBrunnelStripE6insertEiiPKS0_=0x092a7adc _ZN7CHBListI15SGBrunnelVertexE6insertEiiPKS0_=0x092a749c _ZN7CHBListI16SGBrunnelSegmentE6insertEiiPKS0_=0x092a883c */
#include "CG3DBrunnelMgr.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char brunnelMgrFile[] __asm__("s_09a017e8");

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    if ((to == 0 || from == 0 || count < 0) != 0) {
        hbAssertFailed(51, brunnelMgrFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template <class T> CHBList<T> &CHBList<T>::operator=(const CHBList<T> &other)
{
    if (this != &other) {
        CHBList<T> copy(other);
        swap(copy);
    }
    return *this;
}

template <> void hbListCopy<SGBrunnelVertex>(SGBrunnelVertex *to, const SGBrunnelVertex *from, int count) __asm__("FUN_092a640c");
template <> void CHBList<SGBrunnelVertex>::swap(CHBList<SGBrunnelVertex> &other) __asm__("FUN_092a6e34");
template <> CHBList<SGBrunnelVertex>::~CHBList();
template void CHBList<SGBrunnelVertex>::reserve(int count);
template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template CHBList<SGBrunnelVertex> &CHBList<SGBrunnelVertex>::operator=(const CHBList<SGBrunnelVertex> &other);

template void hbListCopy<SGBrunnelSegment>(SGBrunnelSegment *to, const SGBrunnelSegment *from, int count);
template void CHBList<SGBrunnelSegment>::reserve(int count);
template void CHBList<SGBrunnelSegment>::resize(int count, const SGBrunnelSegment &fill);
template void CHBList<SGBrunnelSegment>::remove(int first, int last);

template void hbListCopy<SGBrunnelRoute>(SGBrunnelRoute *to, const SGBrunnelRoute *from, int count);
template void CHBList<SGBrunnelRoute>::resize(int count, const SGBrunnelRoute &fill);

template void hbListCopy<SGBrunnelStrip>(SGBrunnelStrip *to, const SGBrunnelStrip *from, int count);
template CHBList<SGBrunnelStrip>::~CHBList();
template void CHBList<SGBrunnelStrip>::insert(int index, int count, const SGBrunnelStrip *values);
template CHBList<SGBrunnelVertex>::CHBList();
template CHBList<SGBrunnelSegment>::CHBList();
template void CHBList<SGBrunnelVertex>::insert(int index, int count, const SGBrunnelVertex *values);
template void CHBList<SGBrunnelSegment>::insert(int index, int count, const SGBrunnelSegment *values);
