/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-cse-follow-jumps -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN11CGMap2DCtrl11addFeaturesERK7CHBListI12CGMapFeatureERKiS6_S6_=0x08122f94 _ZN11CGMap2DCtrl12showFeaturesERK7CHBListI12CGMapFeatureERKiS6_S6_=0x08122fc8 _ZN7CHBListI12CGMapFeatureED1Ev=0x0811191c _ZN7CHBListI12CGMapFeatureEC1Ev=0x08110b4c _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 */
#include "CGMapViewerApp.h"

extern const CHBTraceInfo traceCGMapViewerAppDbgMsg __asm__("d_09a6cbf4");

static inline bool hasZoom(int zoom)
{
    return zoom == 1;
}

void CGMapViewerApp::requestRouteRange(const CGMapRouteRange &range)
{
    CHBTrace trace(&traceCGMapViewerAppDbgMsg);
    CHBList<CGMapFeature> features;
    if (hasZoom(appendRange(range, &features)) > 0) {
        m_mapCtrl->showFeatures(features, 0, 1, 0);
        updateRouteZoomability(0);
    } else {
        m_mapCtrl->addFeatures(features, 0, 0, 0);
        updateRouteZoomability(1);
    }
}
