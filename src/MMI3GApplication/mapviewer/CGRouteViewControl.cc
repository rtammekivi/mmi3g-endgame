/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGRouteViewControl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceZoomToRoutes __asm__("d_09d8aa24");
extern const CHBTraceInfo traceSetRouteAttributes __asm__("d_09d8aa18");
extern const char s_noMapData[] __asm__("s_09a1133c");
extern const char s_zoomFromCar[] __asm__("s_09a11558");
extern const char s_attributesFromCar[] __asm__("s_09a115a0");

void CGRouteViewControl::zoomToRoutes()
{
    CHBTrace trace(&traceZoomToRoutes);
    CGMutexLock lock(&m_mutex);
    if (!m_view->m_provider) {
        trace.error(s_noMapData);
        return;
    }
    m_view->m_provider->redraw();
}

void CGRouteViewControl::zoomToRoutes(const void *attributes, int autoUpdate, int fromCar, int resetOthers)
{
    CHBTrace trace(&traceZoomToRoutes);
    CGMutexLock lock(&m_mutex);
    trace.info(s_zoomFromCar, fromCar, resetOthers, autoUpdate);
    CGRouteProvider *provider = m_view->m_provider;
    if (!provider) {
        trace.error(s_noMapData);
        return;
    }
    applyAttributes(attributes, autoUpdate);
    provider->zoom(fromCar, resetOthers);
}

void CGRouteViewControl::setRouteAttributes(const void *attributes, int autoUpdate, int fromCar, int resetOthers)
{
    CHBTrace trace(&traceSetRouteAttributes);
    CGMutexLock lock(&m_mutex);
    trace.info(s_attributesFromCar, fromCar, resetOthers, autoUpdate);
    applyAttributes(attributes, autoUpdate);
    m_view->requestRedraw(0);
}
