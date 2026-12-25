/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CGMapViewerAppC1EP23CGMapViewerConfigurator=0x08119ce0 _ZN11CGMap2DCtrl15setMaximumScaleERKf=0x081226bc _ZN13CGMapViewInfoC1ERKiRK9CHBString=0x0810f720 _ZN13CGMapViewInfoD1Ev=0x0810f73c _ZN14CGAutoZoomCtrlC1EP13CGNavPositionP7CHBListIfE=0x08121358 _ZN15CGMapScreenAreaC1Ev=0x08d663f4 _ZN15CGMapWindowInfoC1Ev=0x08d6777c _ZN16CGMapCameraStateC1Ev=0x08d67dec _ZN16CGMapCameraStateD1Ev=0x08111e34 _ZN16CGMapScreenPointC1Ev=0x08d6633c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN17CGMapCommandQueueC1EP14CGMapViewerAppi=0x0811611c _ZN17CGMapManeuverInfoC1Ev=0x0833fb94 _ZN8CGNavRTXC2Ev=0x0815ea9c _ZN18CGMapEventListenerC2Ev=0x081128c0 _ZN18CGMapPickedObjectsC1Ev=0x08d67d90 _ZN15CGNavMapAppStubC2Ev=0x0816637c _ZN19CGManoeuverZoomCtrlC1EP13CGNavPosition=0x081208f0 _ZN19CGMapAllObjectFlagsC1Ev=0x081138a8 _ZN19CGMapAllObjectFlagsD1Ev=0x08111dd8 _ZN7CHBListI20CGMapRestrictionInfoEC1Ev=0x08110bf0 _ZN20CGMapRouteVisibilityC1Eiii=0x08d669fe _ZN25CGMapPosInfoCollectorPartC1Ev=0x0811ef1c _ZN7CHBListI13CGMapViewInfoE6appendERKS0_=0x08119cc4 _ZN7CHBListI13CGMapViewInfoEC1Ev=0x0811294c _ZN7CHBListI14CGMapRouteCardEC1Ev=0x08110b6c _ZN7CHBListI15CGMapObjectFlagEC1Ev=0x08111bec _ZN7CHBListI15CGMapObjectFlagED1Ev=0x08111b94 _ZN7CHBListI15CGMapRouteRangeEC1Ev=0x08110b8c _ZN7CHBListI15CGMapScreenAreaE6appendERKS0_=0x081171ac _ZN7CHBListI15CGMapScreenAreaEC1Ev=0x0810f788 _ZN7CHBListI15CGMapScreenAreaED1Ev=0x08111784 _ZN7CHBListI20CGMapRouteVisibilityE6appendERKS0_=0x081191b8 _ZN7CHBListI20CGMapRouteVisibilityEC1Ei=0x08112b64 _ZN7CHBListIP22CGMapViewConfigurationEixEi=0x0805f3e4 _ZN7CHBListIiE6appendERKi=0x08116270 _ZN7CHBListIiEC1Ev=0x0810f770 _ZN7CHBListIiED1Ev=0x08111b6c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN16CMapTypeZoomListD1Ev=0x08113600 _ZN18CMapTypeScalesListD1Ev=0x08113658 _ZTV14CGMapViewerApp=0x093e8dd8 */
#include "CGMapViewerApp.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6cd8c");
extern unsigned short s_majorVersion __asm__("d_09a6dcc8");
extern unsigned short s_minorVersion __asm__("d_09a6dcca");
extern unsigned short s_patchVersion __asm__("d_09a6dccc");
extern const char s_componentVersion[] __asm__("s_093ea478");
extern const char s_version[] __asm__("s_093ea4a0");
extern const char s_interfaceVersion[] __asm__("s_093ea4d8");

void handleRoutes(CGMapViewerApp *app) __asm__("FUN_08117d1c");
void handleRanges(CGMapViewerApp *app) __asm__("FUN_081183dc");
void handleCards(CGMapViewerApp *app) __asm__("FUN_081184f4");

CGMapViewerApp::CGMapViewerApp(CGMapViewerConfigurator *const configurator)
    : m_views(configurator->views()),
      m_camera(0),
      m_mapCtrl(0),
      m_rgsCtrl(0),
      m_zoomCtrl(0),
      m_jctCtrl(0),
      m_compassCtrl(0),
      m_scaleSource(0),
      m_settings(configurator->settings()),
      m_position(configurator->position()),
      m_trafficCtrl(configurator->trafficCtrl()),
      m_autoZoomCtrl(m_position, &m_scales),
      m_manoeuverZoomCtrl(m_position),
      m_observer(configurator->observer()),
      m_scales(configurator->scales()),
      m_expectedViews(0),
      m_readyViews(0),
      m_commands(self(), 20000),
      m_timer(self()),
      m_routeTimer(self()),
      m_updateTimer(self()),
      m_isRoutePending(1),
      m_isUpdatePending(0),
      m_routeVisibilities(8),
      m_isRouteZoomable(1),
      m_routeStyles(configurator->routeStyles()),
      m_guidanceState(0),
      m_distanceState(0),
      m_lastDestinationId(0)
{
    CHBTrace trace(&s_trace);
    if (trace.isEnabled(64))
        trace.debug(s_componentVersion, s_version);
    if (trace.isEnabled(64))
        trace.debug(s_interfaceVersion, s_majorVersion, s_minorVersion, s_patchVersion);

    int i;
    unsigned char mapCount = 0;
    setMapReady(0);
    for (i = 0; i < m_views->count(); i++) {
        CGMapViewConfiguration *const view = (*m_views)[i];
        switch (view->type()) {
        case 0:
            view->m_instance = (signed char)mapCount;
            view->m_ctrl->setListener(this);
            ((CGMap2DCtrl *)view->m_ctrl)->setScaleTable(m_scales);
            m_mapCtrl = (CGMap2DCtrl *)view->m_ctrl;
            m_mapCtrl->setMaximumScale(m_settings.m_maximumScale);
            if (m_mapCtrl->state().m_language == 0)
                m_viewInfos.append(CGMapViewInfo(0, view->role()));
            if (m_mapCtrl->state().m_language == 1)
                m_viewInfos.append(CGMapViewInfo(1, view->role()));
            if (m_mapCtrl->state().m_language == 2)
                m_viewInfos.append(CGMapViewInfo(2, view->role()));
            m_mapCtrl = 0;
            mapCount++;
            break;
        case 1:
            view->m_ctrl->setListener(this);
            m_viewInfos.append(CGMapViewInfo(3, view->role()));
            break;
        case 2:
            view->m_ctrl->setListener(this);
            m_viewInfos.append(CGMapViewInfo(6, view->role()));
            break;
        case 3:
            view->m_ctrl->setListener(this);
            m_viewInfos.append(CGMapViewInfo(4, view->role()));
            break;
        case 4:
            view->m_ctrl->setListener(this);
            m_viewInfos.append(CGMapViewInfo(8, view->role()));
            break;
        case 5:
            view->m_ctrl->setListener(this);
            m_viewInfos.append(CGMapViewInfo(9, view->role()));
            break;
        }
        m_expectedViews |= 1 << i;
    }
    setMapViewInfos(m_viewInfos);
    initialize();
    if (m_position)
        m_position->setListener(this);
    if (m_trafficCtrl)
        m_trafficCtrl->setListener(this);
    m_autoZoomCtrl.setListener(this);
    m_autoZoomCtrl.setZooms(configurator->dayZooms(), configurator->nightZooms());
    m_manoeuverZoomCtrl.setListener(this);
    m_manoeuverZoomCtrl.setScales(configurator->typeScales());
    if (m_observer)
        m_observer->setListener(this);
    m_posInfoCollector.setListener(this);
    m_activeView = m_settings.m_selectedView;
    if (m_views->count() > m_activeView)
        m_activeViewType = (*m_views)[m_activeView]->type();
    requestAutoZoom(m_settings.m_isAutoZoomEnabled);
    requestManoeuverZoom(m_settings.m_isManoeuverZoomEnabled);
    CHBList<int> views;
    CHBList<CGMapScreenArea> areas;
    for (i = 0; i < m_views->count(); i++) {
        views.append(0);
        areas.append(CGMapScreenArea());
    }
    for (i = 0; i < 9; i++)
        m_routeVisibilities.append(CGMapRouteVisibility(i, 1, 1));
    i = 0;
    requestAllObjectFlags(configurator->objectFlags());
    m_routeHandler.connect(handleRoutes, this);
    m_rangeHandler.connectRanges(handleRanges, this);
    m_cardHandler.connectCards(handleCards, this);
    m_scrollState.m_0 = 3;
    m_isScrollRequested = 0;
    m_scrollState.m_4 = -1;
    setMapVisibleViews(views);
    setMapFrozenViews(views);
    setMapScreenAreas(areas);
    setMapCenterPoint(CGMapScreenPoint());
    setMapScaleTable(m_scales);
    setMapManoeuverZoomState(0);
    setMapScaleFixed(0);
    setMapAutoZoomState(0);
    setMapZoomListMode(0);
    setMapRotation(0);
    setMapRecommendedScale(0.0f);
    setMapRouteState(0);
    setMapSelectionStyles(m_routeStyles);
    setMapObjectFlags(CGMapAllObjectFlags());
}
