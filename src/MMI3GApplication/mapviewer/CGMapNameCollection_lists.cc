/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _Z10hbListCopyI17CGMapPlacedTargetEvPT_PKS1_i=0x09285390 _ZN7CHBListI17CGMapPlacedTargetEC1ERKS1_=0x0928541c _ZN7CHBListI17CGMapPlacedTargetE6removeEii=0x09285650 _ZN7CHBListI17CGMapPlacedTargetE6insertEiiPKS0_=0x092856d8 _ZN17CGMapPlacedTargetC1Ev=0x092a31ec _ZTV15CGMapPlacedItem=0x09a00804 _ZTV17CGMapPlacedTarget=0x09a0135c _Z10hbListCopyI15SGMapNameMarkerEvPT_PKS1_i=0x092848d8 _ZN7CHBListI15SGMapNameMarkerEC1Ei=0x0928183c _ZN7CHBListI15SGMapNameMarkerE6removeEii=0x09284860 _ZN7CHBListI15SGMapNameMarkerE6insertEiiPKS0_=0x09284944 _ZN7CHBListI14SGMapNamePlaceEC1Ei=0x092818ac _ZN7CHBListI14SGMapTargetPoiEC1Ei=0x09281c10 _ZN7CHBListI20SGMapTargetReferenceEC1Ei=0x09281754 _Z10hbListCopyI18CGMapPlacedTmcSignEvPT_PKS1_i=0x09284d1c _ZN7CHBListI18CGMapPlacedTmcSignE6removeEii=0x09284c6c _ZN7CHBListI18CGMapPlacedTmcSignE6insertEiiPKS0_=0x09284dd4 _ZN18CGMapPlacedTmcSignC1Ev=0x092a3338 _ZN7CHBListIiEaSERKS0_=0x0808ab5c */
#define CGMAPNAMECOLLECTION_LISTS
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, mapNameFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<SGMapNameMarker>(SGMapNameMarker *dst, const SGMapNameMarker *src, int n);
template void hbListCopy<CGMapPlacedTarget>(CGMapPlacedTarget *dst, const CGMapPlacedTarget *src, int n);
template void hbListCopy<CGMapPlacedTmcSign>(CGMapPlacedTmcSign *dst, const CGMapPlacedTmcSign *src, int n);
template CHBList<CGMapPlacedTarget>::CHBList(const CHBList<CGMapPlacedTarget> &other);
template void CHBList<CGMapPlacedTarget>::remove(int first, int last);
template void CHBList<CGMapPlacedTarget>::insert(int index, int n, const CGMapPlacedTarget *values);
template void CHBList<CGMapPlacedTmcSign>::remove(int first, int last);
template void CHBList<CGMapPlacedTmcSign>::insert(int index, int n, const CGMapPlacedTmcSign *values);
template CHBList<SGMapNameMarker>::CHBList(int capacity);
template void CHBList<SGMapNameMarker>::remove(int first, int last);
template void CHBList<SGMapNameMarker>::insert(int index, int n, const SGMapNameMarker *values);
template CHBList<SGMapNamePlace>::CHBList(int capacity);
template CHBList<SGMapTargetPoi>::CHBList(int capacity);
template CHBList<SGMapTargetReference>::CHBList(int capacity);
