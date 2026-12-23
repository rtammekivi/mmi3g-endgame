/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZTV19CGMapNameCollection=0x099fd7f8 _ZTV19CGMapNameTileSource=0x09a00f64 _ZTV19CGMapNameIconSource=0x099fe708 _ZTV19CGMapNameAreaSource=0x099fe718 _ZN19CGMapNameCollectionD1Ev=0x09281ad8 _ZN19CGMapNameCollectionD0Ev=0x09281998 _ZN19CGMapNameTileSourceD2Ev=0x092a187c _ZN7CHBListI18CGMapPlacedTmcSignED1Ev=0x0927f7ec _ZN7CHBListI15SGMapNameMarkerED1Ev=0x0927f7b0 _ZN7CHBListI17CGMapPlacedTargetED1Ev=0x0927f848 _ZN7CHBListI14SGMapTargetPoiED1Ev=0x0816ad6c _ZN7CHBListIP27CGMapNameCollectionListenerED2Ev=0x0805f374 _ZN7CHBListI14SGMapNamePlaceED1Ev=0x08d33c14 _ZN16CGMapVisibleAreaD1Ev=0x093c76e4 _ZN15SGMapNameSourceD1Ev=0x092a33c4 _ZN19CGMapNameTextSourceD1Ev=0x092a3170 _ZN17CGMapStyleFillingD2Ev=0x092a274c _ZN14CGMapNameMutexD1Ev=0x080847ec */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

CGMapNameCollection::~CGMapNameCollection()
{
    delete[] m_visibleTypes;
    m_visibleTypes = 0;
}
