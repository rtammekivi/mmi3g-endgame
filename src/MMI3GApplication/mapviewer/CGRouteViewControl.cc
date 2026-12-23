/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGRouteViewControl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceZoomToRoutes __asm__("d_09d8aa24");
extern const CHBTraceInfo traceSetRouteAttributes __asm__("d_09d8aa18");
extern const CHBTraceInfo traceDescriptors __asm__("d_09d8aa0c");
extern const char s_noRouteData[] __asm__("s_09a11534");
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

void CGRouteViewControl::applyAttributes(CGRouteDescriptorList &descriptors, int autoUpdate)
{
    CHBTrace trace(&traceDescriptors);
    logDescriptors(descriptors);
    CGRouteProvider *provider = m_view->m_provider;
    if (!provider) {
        trace.error(s_noRouteData);
        return;
    }
    if (autoUpdate)
        provider->beginRoutes();
    for (int i = 0; i < descriptors.count(); i++) {
        const CGRouteDescriptor &descriptor = descriptors.at(i);
        if (descriptor.m_hasRoute)
            applyRouteCard(descriptor, provider);
        if (descriptor.m_hasSegment)
            applySegmentCard(descriptor, provider);
    }
    if (autoUpdate)
        provider->endRoutes();
    provider->updateRoutes();
}

void CGRouteViewControl::zoomToRoutes(CGRouteDescriptorList &descriptors, int autoUpdate, int fromCar, int resetOthers)
{
    CHBTrace trace(&traceZoomToRoutes);
    CGMutexLock lock(&m_mutex);
    trace.info(s_zoomFromCar, fromCar, resetOthers, autoUpdate);
    CGRouteProvider *provider = m_view->m_provider;
    if (!provider) {
        trace.error(s_noMapData);
        return;
    }
    applyAttributes(descriptors, autoUpdate);
    provider->zoom(fromCar, resetOthers);
}

void CGRouteViewControl::setRouteAttributes(CGRouteDescriptorList &descriptors, int autoUpdate, int fromCar, int resetOthers)
{
    CHBTrace trace(&traceSetRouteAttributes);
    CGMutexLock lock(&m_mutex);
    trace.info(s_attributesFromCar, fromCar, resetOthers, autoUpdate);
    applyAttributes(descriptors, autoUpdate);
    m_view->requestRedraw(0);
}
