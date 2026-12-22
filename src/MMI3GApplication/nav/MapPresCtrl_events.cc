/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CRouteStyleC1Eiii=0x08d669fe _ZN15CRouteStyleListC1Ev=0x08110bac _ZN15CRouteStyleListD1Ev=0x08111b44 __fpscr_values=0x09a61230 _ZN10SGPositionC1ERKiS1_=0x080c0750 _ZN10SGPositionD1Ev=0x0834043a _ZN13SGMapViewPortC1Ev=0x08d666bc _ZN14CZoomLevelListC1Ev=0x081231d0 _ZN14CZoomLevelListD1Ev=0x08111b1c _ZN18CManoeuvreViewListC1Ev=0x08085636 _ZN18CManoeuvreViewListD1Ev=0x0808588c _ZN16CRouteDescriptorC1ERKiRK9CHBStringS1_S1_S1_=0x08d66048 _ZN16CRouteDescriptorD1Ev=0x08d6608c _ZN20CRouteDescriptorListC1Ev=0x0816afe4 _ZN20CRouteDescriptorListD1Ev=0x0816adc8 */
#include "MapPresCtrl.h"

void MapPresCtrl::onLocationsChange(const CLocationsChange &change)
{
    const CChangedProperty &property = change.property();
    switch (property.m_source) {
    case 0:
        onRouteBrowserUpdate(property.m_routeBrowserChange);
        break;
    case 1:
        onLocationsUpdate(property.m_locationsChange);
        break;
    }
}
