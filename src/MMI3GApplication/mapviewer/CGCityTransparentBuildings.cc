/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGSceneryRangeEntryC1ERKiRK14CGSceneryRange=0x0936361c _ZN7CHBListI25CGCityTransparentBuildingE6insertEiiPKS0_=0x09364d38 _ZN7CHBListI25CGCityTransparentBuildingE7reserveEi=0x09365454 _ZdaPv=0x0807e79c _Znaj=0x0807e760 __movstrSI12_i4=0x0804d180 _ZN25CGCityTransparentBuildingC1Ev=0x09362724 */
#include "CGCityModelRendererBase.h"

template <> void hbListCopy(CGCityTransparentBuilding *to, const CGCityTransparentBuilding *from, int count)
    __asm__("FUN_09364cc8");

template void CHBList<CGCityTransparentBuilding>::insert(int index, int count, const CGCityTransparentBuilding *values);
template void CHBList<CGCityTransparentBuilding>::reserve(int capacity);

CGSceneryRangeEntry::CGSceneryRangeEntry(const int &key, const CGSceneryRange &value) : m_key(key), m_value(value)
{
}
