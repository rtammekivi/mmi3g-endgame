/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CRouteStyleC1Eiii=0x08d669fe _ZN15CRouteStyleListC1Ev=0x08110bac _ZN15CRouteStyleListD1Ev=0x08111b44 __fpscr_values=0x09a61230 _ZN10SGPositionC1ERKiS1_=0x080c0750 _ZN10SGPositionD1Ev=0x0834043a _ZN13SGMapViewPortC1Ev=0x08d666bc _ZN14CZoomLevelListC1Ev=0x081231d0 _ZN14CZoomLevelListD1Ev=0x08111b1c _ZN18CManoeuvreViewListC1Ev=0x08085636 _ZN18CManoeuvreViewListD1Ev=0x0808588c _ZN16CRouteDescriptorC1ERKiRK9CHBStringS1_S1_S1_=0x08d66048 _ZN16CRouteDescriptorD1Ev=0x08d6608c _ZN20CRouteDescriptorListC1Ev=0x0816afe4 _ZN20CRouteDescriptorListD1Ev=0x0816adc8 */
#include "MapPresCtrl.h"

extern const CHBTraceInfo traceZoomListIndex __asm__("d_09ce0494");
extern const CHBTraceInfo traceRouteStyles __asm__("d_09ce0440");
extern const CHBTraceInfo traceZoomLevels __asm__("d_09ce044c");
extern const char s_mapPresCtrlUpdateManoeuvreViewsAvailableIDType[] __asm__("s_095604b4");
extern const char s_mapPresCtrlNewManoeuverLD[] __asm__("s_095604f4");
extern const char s_mapPresCtrlNewMetricSystem[] __asm__("s_09560514");
extern const char s_mapPresCtrlNewCalculatedRoute[] __asm__("s_0955f5f4");
extern const char s_mapPresCtrlRoute[] __asm__("s_0955f61c");
extern const char s_mapPresCtrlHighlightNewRoute[] __asm__("s_0955f634");
extern const char s_mapPresCtrlNotHighlightedNewRoute[] __asm__("s_0955f65c");
extern const char s_mapPresCtrlReplaceZoomscale[] __asm__("s_0955fde8");
extern const char s_mapPresCtrlUpdateZoomListSizeOfZoomLevel[] __asm__("s_0955fe14");
void MapPresCtrl::onLocationsUpdate(int change)
{
    CHBTrace trace(&traceZoomListIndex);
    switch (change) {
    case 7: {
        SGMapViewPort viewPort;
        viewPort.m_position = m_locations.locationPosition();
        viewPort.m_index = m_locationIndex;
        int status = m_app->m_status;
        const CScaleList &scales = m_app->m_scales;
        if (status == 2 && scales.m_count > m_locationView)
            viewPort.m_scale = scales[m_locationView];
        setViewPort(viewPort);
        break;
    }
    case 1:
        if (m_offeredView != 5) {
            CManoeuvreViewList views;
            trace.info(s_mapPresCtrlUpdateManoeuvreViewsAvailableIDType, m_offeredManoeuvre, (unsigned char)m_offeredView);
            views.append((unsigned char)m_offeredView);
            updateManoeuvreViews(views);
        } else {
            m_locations.requestManoeuvre();
        }
        break;
    case 3:
        if (m_hasDestinationFlags)
            updateRouteStyles();
        updateDestinationFlags();
        break;
    case 2:
        updateDestinationFlags();
        break;
    case 4:
        if (m_hasDestinationFlags)
            setRemainingWaypoints(m_locations.pendingWaypoints());
        break;
    case 0:
        trace.info(s_mapPresCtrlNewManoeuverLD);
        break;
    case 6:
        trace.info(s_mapPresCtrlNewMetricSystem);
        updateMetricSystem(m_locations.metricSystem());
        break;
    case 8:
        if (m_mode == 9)
            requestSetLocation(2, m_locations.waypointCount());
        break;
    }
}

void MapPresCtrl::highlightRoute()
{
    CHBTrace trace(&traceRouteStyles);
    CRouteDescriptorList descriptors;
    int index = 0;
    if (m_mode == 6) {
        const CMapCalculatedRouteList &routes = m_app->m_calculatedRoutes;
        if (trace.isEnabled(64))
            trace.debug(s_mapPresCtrlNewCalculatedRoute, routes.count());
        for (int i = 0; i < routes.count(); i++) {
            unsigned int type = routes[i].m_type;
            if (type == 4) {
                if (trace.isEnabled(64))
                    trace.debug(s_mapPresCtrlRoute, i);
                if (index == m_activeRoute) {
                    trace.info(s_mapPresCtrlHighlightNewRoute, i);
                    const CMapCalculatedRoute &route = routes[i];
                    descriptors.append(CRouteDescriptor(type, route.m_name, 8, 1, 1));
                } else {
                    trace.info(s_mapPresCtrlNotHighlightedNewRoute, i);
                    const CMapCalculatedRoute &route = routes[i];
                    CRouteDescriptor descriptor(type, route.m_name, type, 1, 1);
                    descriptors.insert(0, 1, &descriptor);
                }
                index++;
            }
        }
        if (descriptors.count() > 0)
            setRouteDescriptors(descriptors);
    }
}

extern const double zoomLevelTable[][40] __asm__("d_0955dafc");

void MapPresCtrl::updateMetricSystem(int metricSystem)
{
    CHBTrace trace(&traceZoomLevels);
    int index = 0;
    int unit = 0;
    CZoomLevelList scales;
    CZoomLevelList levels;
    if (metricSystem == 3 || metricSystem == 4)
        unit = 1;
    while (zoomLevelTable[unit][index] > 0.0) {
        double level = zoomLevelTable[unit][index];
        levels.append(level * 1.64666395);
        scales.append(level);
        index++;
    }
    if (unit == 0) {
        trace.info(s_mapPresCtrlReplaceZoomscale, 17, levels[17], 799998.7468285);
        levels[17] = 799998.7468285;
    }
    if (trace.isEnabled(64))
        trace.debug(s_mapPresCtrlUpdateZoomListSizeOfZoomLevel, levels.count());
    setZoomLevels(scales);
    updateZoomLevels(levels);
}
