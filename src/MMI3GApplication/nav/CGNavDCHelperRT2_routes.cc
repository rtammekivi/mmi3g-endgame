/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN15CGMapRouteStateC1Ev=0x08d316c8 _ZN17CNavRoadSegmentIdC1ERKS_=0x081b034c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN16CNavRoadPositionC1E17CNavRoadSegmentIdbiii=0x08164e74 _ZN16CNavRoadPositionD1Ev=0x0804d44c _ZN14CGMapRouteWaysC1Ev=0x08164f0c _ZN14CGMapRouteWaysD1Ev=0x08111cdc _ZN16CGMapFeatureInfoC1ERK14CGMapRoutePath=0x08338c2c _ZN16CGMapFeatureInfoD1Ev=0x08338b6c _ZN12CGMapFeatureC1ERK16CGMapFeatureInfoiii=0x08d305a4 _ZN12CGMapFeatureD1Ev=0x08d30690 _ZN7CHBListI12CGMapFeatureEC1Ev=0x08110b4c _ZN7CHBListI12CGMapFeatureE6appendERKS0_=0x08117640 _ZN7CHBListI16CGMapFeatureInfoEC1Ev=0x081119d0 _ZN7CHBListI16CGMapFeatureInfoED1Ev=0x08111974 */
#include "CGNavDCHelperRT2.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f940");
extern const char waysFormat[] __asm__("s_0984dbdc");
extern const char cardFormat[] __asm__("s_0984dc10");
extern const char routesFormat[] __asm__("s_0984dc4c");
extern const char routeFormat[] __asm__("s_0984dc84");

class CNavRoadPosition {
public:
    CNavRoadPosition(CNavRoadSegmentId id, bool isDrivenLeft, int time, int direction, int type);
    ~CNavRoadPosition();

private:
    int m_data[8];
};

class CGMapRouteWays : public CGMapRoutePath {
public:
    CGMapRouteWays();
    ~CGMapRouteWays();
    void append(const CNavRoadPosition &position) __asm__("FUN_0816535c");
};

CGMapFeatureInfo CGNavDCHelperRT2::getRoutePath(int type) const
{
    CHBTrace trace(&traceInfo);
    CHBList<CGMapFeatureInfo> infos;
    CGMapRouteWays ways;
    int i = m_routes.count();
    while (i > 0) {
        i--;
        if (type == m_routes[i].m_type)
            ways.append(CNavRoadPosition(m_routes[i].m_id, m_isDrivenLeft, m_routes[i].m_usage, m_routes[i].m_type, 0));
    }
    if (trace.isEnabled(64))
        trace.debug(waysFormat, type, ways.m_count);
    return CGMapFeatureInfo(ways);
}

CHBList<CGMapFeature> CGNavDCHelperRT2::getRouteCards(const CGMapRouteRequest &request) const
{
    CHBTrace trace(&traceInfo);
    CGMapRouteWays ways;
    CHBList<CGMapFeature> features;
    CGMapRouteState route;
    int i = m_routes.count();
    CHBString name;
    while (i > 0) {
        i--;
        route = m_routes[i];
        if ((request.id() == route.m_id && request.type() == route.m_type) != 0) {
            if (trace.isEnabled(8))
                trace.info(cardFormat, request.type(), route.m_id.toString(name).c_str());
            ways.append(CNavRoadPosition(route.m_id, m_isDrivenLeft, route.m_usage, route.m_type, 0));
            features.append(CGMapFeature(CGMapFeatureInfo(ways), request.color(), request.isVisible(), request.nightColor()));
            break;
        }
    }
    return features;
}

int CGNavDCHelperRT2::mergeMapviewerRoutes(const CGMapRouteStateList &routes)
{
    CHBTrace trace(&traceInfo);
    m_routes = routes;
    if (trace.isEnabled(8)) {
        CGMapRouteState route;
        CHBString name;
        if (trace.isEnabled(64))
            trace.debug(routesFormat, routes.count());
        for (int i = 0; i < routes.count(); i++) {
            route = routes.at(i);
            if (trace.isEnabled(64))
                trace.debug(routeFormat, route.m_id.toString(name).c_str(), route.m_type, route.m_usage);
        }
    }
    return 1;
}
