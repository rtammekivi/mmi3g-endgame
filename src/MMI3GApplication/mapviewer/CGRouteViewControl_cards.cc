/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CGRouteViewSettingD1Ev=0x09341474 */
#include "CGRouteViewControl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLogDescriptors __asm__("d_09d8a9dc");
extern const CHBTraceInfo traceSegmentCard __asm__("d_09d8a9f4");
extern const CHBTraceInfo traceRouteCard __asm__("d_09d8aa00");
extern const char s_segmentCard[] __asm__("s_09a1136c");
extern const char s_noDetailLevel[] __asm__("s_09a113ac");
extern const char s_descriptorStyle[] __asm__("s_09a113fc");
extern const char s_wayId[] __asm__("s_09a11434");
extern const char s_segmentId[] __asm__("s_09a11460");
extern const char s_routeCard[] __asm__("s_09a114a4");
extern const char s_modifiedSetting[] __asm__("s_09a114e4");
extern const char s_oldSetting[] __asm__("s_09a11510");

void CGRouteViewControl::applySegmentCard(const CGRouteDescriptor &descriptor, CGRouteProvider *provider)
{
    CHBTrace trace(&traceSegmentCard);
    const CGRouteSegmentCard &card = descriptor.segmentCard();
    CGRouteViewSetting setting = provider->findSetting(card.segment(), card.updates());
    if (trace.isEnabled(8)) {
        char name[36];
        trace.info(s_segmentCard, routeName(card.m_segment, name), setting.isValid(), card.updates());

    }
    if (!setting.isValid())
        setting = provider->createSetting(card.segment());
    if (card.detail() == 1) {
        setting.setUpdates(card.updates());
        setting.setAttributes(descriptor.visible(), descriptor.color(), descriptor.style(), descriptor.zoomable());
    } else if (card.detail() > 1) {
        setting.setUpdates(card.updates());
        setting.setSegment(card.first(), card.last() + 1, descriptor.visible(), descriptor.color(), descriptor.style(),
                           descriptor.zoomable());
    } else {
        trace.error(s_noDetailLevel);
    }
    if (descriptor.visible()) {
        if (setting.segmentCount() || setting.color() != -1 || setting.style() != -1)
            provider->showRoute(card.segment());
        else
            provider->hideRoute(card.segment());
    }
}

void CGRouteViewControl::logDescriptors(CGRouteDescriptorList &descriptors)
{
    CHBTrace trace(&traceLogDescriptors);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < descriptors.count(); i++) {
            const CGRouteDescriptor &descriptor = descriptors.at(i);
            trace.info(s_descriptorStyle, descriptor.style(), descriptor.color(), descriptor.visible(),
                       descriptor.zoomable());
            if (descriptor.m_hasRoute) {
                const CGRouteWayList &ways = descriptor.routeCard().m_ways;
                for (int j = 0; j < ways.count(); j++) {
                    char name[36];
                    trace.info(s_wayId, routeName(ways.at(j).segment(), name), ways.at(j).updates());
                }
            }
            if (descriptor.m_hasSegment) {
                char name[36];
                const CGRouteSegmentCard &card = descriptor.segmentCard();
                trace.info(s_segmentId, routeName(card.segment(), name), card.detail(), card.first(), card.last(),
                           card.updates());
            }
        }
    }
}

void CGRouteViewControl::applyRouteCard(const CGRouteDescriptor &descriptor, CGRouteProvider *provider)
{
    CHBTrace trace(&traceRouteCard);
    const CGRouteWayList &ways = descriptor.routeCard().m_ways;
    for (int i = 0; i < ways.count(); i++) {
        const CGRouteWay &way = ways.at(i);
        const CGRouteId &route = way.segment();
        CGRouteViewSetting setting = provider->routeSetting(route);
        int updates = provider->updatesOf(route);
        if (trace.isEnabled(8)) {
            char name[36];
            trace.info(s_routeCard, routeName(route, name), setting.isValid(), updates, way.updates());
        }
        int isValid = setting.isValid();
        if (isValid && way.updates() != updates) {
            setting.setAttributes(2, -2, -2, 2);
            trace.info(s_modifiedSetting, setting.zoomable(), setting.updates());
            isValid = 0;
        }
        trace.info(s_oldSetting, setting.zoomable(), setting.updates());
        if (!isValid)
            setting = provider->createSetting(route);
        setting.setUpdates(way.updates());
        setting.setAttributes(descriptor.visible(), descriptor.color(), descriptor.style(), descriptor.zoomable());
        if (descriptor.visible()) {
            if (setting.segmentCount() || setting.color() != -1 || setting.style() != -1)
                provider->showRoute(route);
            else
                provider->hideRoute(route);
        }
    }
}
