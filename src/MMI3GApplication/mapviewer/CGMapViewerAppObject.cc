/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CMapViewerAppStubD2Ev=0x08166264 _ZN21CMapViewerNavObserverD2Ev=0x0815e8dc _ZN25CMapViewerFeatureListenerD2Ev=0x081128a0 _ZN23CMapViewerTimerListenerD2Ev=0x080857fc _ZN22CMapViewerRestrictionsD1Ev=0x08111c00 _ZN15CMapViewerRouteD1Ev=0x0810f6b4 _ZN19CMapViewerManoeuvreD1Ev=0x08111e34 _ZN18CMapViewerGuidanceD1Ev=0x08111804 _ZN24CMapViewerVisibilityListD1Ev=0x08111b94 _ZN22CMapViewerPoiCollectorD1Ev=0x08121310 _ZN27CMapViewerPositionCollectorD1Ev=0x081208b4 _ZN21CMapViewerFeatureCtrlD1Ev=0x0811ee9c _ZN20CMapViewerZoomLevelsD1Ev=0x08111b1c _ZN22CMapViewerDestinationsD1Ev=0x08111c58 _ZN22CMapViewerCommandQueueD1Ev=0x08112ae4 _ZN16CHBPeriodicTimerD1Ev=0x08094ab4 _ZN21CMapViewerRouteStylesD1Ev=0x08111b44 _ZN20CMapViewerRouteCardsD1Ev=0x08111ac0 _ZN21CMapViewerRouteRangesD1Ev=0x08111a68 _ZN15CMapViewerFlagsD1Ev=0x08111cb4 _ZN18CMapViewerPositionD1Ev=0x0833fb48 _ZTV20CGMapViewerAppObject=0x093e8dd8 _ZN20CGMapViewerAppObjectD1Ev=0x081165d0 _ZN20CGMapViewerAppObjectD0Ev=0x081162ec _ZdlPv=0x0807e414 _ZN14CMapViewerViewD1Ev=0x0812681c _ZN18CMapViewerViewListD1Ev=0x0805f374 */
#include "CGMapViewerAppObject.h"

CGMapViewerAppObject::~CGMapViewerAppObject()
{
    if (m_views != 0) {
        for (int i = m_views->count() - 1; i >= 0; i--) {
            delete (*m_views)[i];
            m_views->remove(i, i);
        }
        delete m_views;
        m_views = 0;
    }
    if (m_routeState != 0) {
        delete m_routeState;
        m_routeState = 0;
    }
    if (m_trafficState != 0) {
        delete m_trafficState;
        m_trafficState = 0;
    }
}
