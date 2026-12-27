/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN20CGMapSelectedSegmentC1Ev=0x08d316c8 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _Z10hbListCopyI20CGMapSelectedSegmentEvPT_PKS1_i=0x08123d84 _Z10hbListCopyI17CNavRoadSegmentIdEvPT_PKS1_i=0x08d29d14 _Z10hbListCopyI16CGMapRestrictionEvPT_PKS1_i=0x08124630 _ZN7CHBListI20CGMapSelectedSegmentE6insertEiiPKS0_=0x08d39000 _ZN7CHBListI17CNavRoadSegmentIdE6insertEiiPKS0_=0x08d38a6c _ZN7CHBListI16CGMapRestrictionE7reserveEi=0x08d2d5f0 */
#include "CHBList.h"
#include "CGMapRestriction.h"
#include "CGMapView.h"

template <> void hbListCopy(CGMapSelectedSegment *dst, const CGMapSelectedSegment *src, int n);
template <> void hbListCopy(CNavRoadSegmentId *dst, const CNavRoadSegmentId *src, int n);

template <> void CHBList<CGMapSelectedSegment>::remove(int first, int last) __asm__("FUN_08d38944");

template <> void CHBList<CGMapSelectedSegment>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count = count() + (first - last) - 1;
}

template void CHBList<CGMapSelectedSegment>::insert(int index, int n, const CGMapSelectedSegment *values);
template void CHBList<CNavRoadSegmentId>::insert(int index, int n, const CNavRoadSegmentId *values);
template void CHBList<CGMapRestriction>::reserve(int n);
