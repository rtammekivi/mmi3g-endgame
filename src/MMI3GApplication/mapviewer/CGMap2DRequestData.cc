/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN18CGMap2DCameraStateC1Ev=0x08d30aa4 _ZN11CGMap2DRectC1Ev=0x080bbd60 _ZN16CGMap2DScaleListC1Ev=0x08124b04 _ZN19CGMap2DObjectFilterC1Ev=0x08d2e468 _ZN19CGMap2DObjectStatesC1Ev=0x08d32668 _ZN14CGMap2DHotAreaC1Ev=0x08d314ec _ZN18CGMap2DFeatureListC1Ev=0x08110b4c _ZN14CGMap2DFeatureC1Ev=0x08d30564 _ZN15CGMap2DIconListC1Ev=0x08122f14 _ZN13CGMap2DIdListC1Ev=0x08073e7c _ZN11CGMap2DAreaC1Ev=0x08d31cb4 _ZN15CGMap2DDragListC1Ev=0x0816ada8 _ZN15CGMap2DLocationC1Ev=0x08343ed8 _ZN18CGMap2DRequestDataC1Ev=0x08d2e5c0 _ZN18CGMap2DRequestDataC1ER14CHBInputStream=0x08d2f508 */
#include "CGMap2DRequestData.h"

CGMap2DRequestData::CGMap2DRequestData()
{
}

CGMap2DRequestData::CGMap2DRequestData(CHBInputStream &stream)
{
    stream >> *this;
}
