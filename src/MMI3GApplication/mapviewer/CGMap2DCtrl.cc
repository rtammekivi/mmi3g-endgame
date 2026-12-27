/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN16CGMapGeoPositionC1ERK12CNavPosition=0x08d66588 _ZNK7CHBListI20CGMapRestrictionInfoEixEi=0x08114288 _ZN7CHBListI16CGMapRestrictionE6appendERKS0_=0x081247f0 _ZN7CHBListI16CGMapRestrictionED1Ev=0x08123058 _ZN7CHBListI16CGMapRestrictionEC1Ev=0x08122f14 _ZNK7CHBListI15CGMapObjectFlagEixEi=0x08114250 _ZN7CHBListI16CGMapObjectStateE6appendERKS0_=0x08124584 _ZN7CHBListI16CGMapObjectStateED1Ev=0x08123080 _ZN7CHBListI16CGMapObjectStateEC1Ev=0x08d32668 _ZN11CGMap2DCtrl16showRestrictionsERK7CHBListI20CGMapRestrictionInfoE=0x0812480c _ZN11CGMap2DCtrl16showObjectStatesERK7CHBListI15CGMapObjectFlagE=0x081245a0 _ZN11CGMap2DCtrl12processEventERK12CHBEventBase=0x08123ee4 _ZN11CGMap2DCtrl4dragERK10CGMapPointRKiS4_=0x0812286c _ZN11CGMap2DCtrl17scrollByDirectionEPKvS1_RKiS3_=0x08122db4 _ZN11CGMap2DCtrl16scrollByDistanceEPKvS1_RKiS3_=0x08122d90 _ZN11CGMap2DCtrl11addFeaturesERK7CHBListI12CGMapFeatureERKiS6_S6_=0x08122f94 _ZN11CGMap2DCtrl12showFeaturesERK7CHBListI12CGMapFeatureERKiS6_S6_=0x08122fc8 _ZN11CGMap2DCtrl11addFeaturesERK7CHBListI16CGMapFeatureInfoERKiS6_S6_S6_S6_S6_=0x08124a10 _ZN11CGMap2DCtrl12showFeaturesERK7CHBListI16CGMapFeatureInfoERKiS6_S6_S6_=0x08124940 _ZN7CHBListI12CGMapFeatureE6appendERKS0_=0x08117640 _ZN7CHBListI12CGMapFeatureED1Ev=0x0811191c _ZN7CHBListI12CGMapFeatureEC1Ev=0x08110b4c _ZNK7CHBListI16CGMapFeatureInfoEixEi=0x08112294 _ZN12CGMapFeatureD1Ev=0x08d30690 _ZN12CGMapFeatureC1ERK16CGMapFeatureInfoiii=0x08d305a4 _ZN12CGMapFeatureC1ERK16CGMapFeatureInfoiiii=0x08d305f0 memcpy=0x08049910 _Znwj=0x0807e738 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _Z10hbListCopyI13CGMapManeuverEvPT_PKS1_i=0x080c16b0 _ZN7CHBListI13CGMapManeuverEC1Ev=0x080c09d4 _ZN7CHBListI13CGMapManeuverEaSERKS1_=0x08125720 _ZN7CHBListI13CGMapManeuverEixEi=0x08125568 _ZN7CHBListI13CGMapManeuverE6resizeEiRKS0_=0x0812580c _ZN7CHBListI13CGMapManeuverE5clearEv=0x0812588c _ZN7CHBListI13CGMapManeuverE7reserveEi=0x08125760 _ZN7CHBListI13CGMapManeuverEC1ERKS1_=0x08125680 _ZN12CGMapJctCtrl12findManeuverERKhiP13CGMapManeuver=0x081255a0 _ZN12CGISZoomCtrl12findManeuverERKhiP13CGMapManeuver=0x08125ec8 _ZN12CGISZoomCtrl13applySettingsEi=0x08125e58 _ZN12CGISZoomCtrl19requestShowManeuverERK17CGMapManeuverInfo=0x08125aa0 _ZN12CGISZoomCtrl10setEnabledEi=0x08125a5c _ZN16CGISZoomViewport11setViewportERK13CGMapViewport=0x08126284 _ZN13CGISZoomScaleC2EP13CGISZoomProxy=0x08125a18 _ZN16CGISZoomViewportC2EP13CGISZoomProxy=0x08125fb4 _ZN14CGISZoomClientC2Ev=0x08d27668 _ZN12CGISZoomZoomC2EP13CGISZoomProxyP14CGISZoomClient=0x08125dac _ZN14CGISZoomWindowC2EP13CGISZoomProxy=0x08125cf8 _ZN12CGISZoomCtrl12processEventERK12CHBEventBase=0x0812615c _ZN12CGISZoomCtrlC1EP13CGISZoomProxyhRK16CGISZoomSettings=0x08126004 _ZTV12CGISZoomCtrl=0x093ebeb4 _ZN18CGMapCompassClientC2Ev=0x08d233a0 _ZN16CGMapCompassZoomC2EP17CGMapCompassProxy=0x08121dd8 _ZN18CGMapCompassWindow7setSizeERK10CGMapPoint=0x08121f2c _ZN18CGMapCompassWindowC2EP17CGMapCompassProxy=0x08121d6c _ZN16CGMapCompassCtrlC1EP17CGMapCompassProxyh=0x08121df4 _ZTV16CGMapCompassCtrl=0x093ebb58 _ZN14CGMapJctClientC2Ev=0x08d24f08 _ZN12CGMapJctZoomC2EP13CGMapJctProxyP14CGMapJctClient=0x08125334 _ZN14CGMapJctWindow7setSizeERK10CGMapPoint=0x081254e8 _ZN14CGMapJctWindowC2EP13CGMapJctProxy=0x081252c8 _ZN12CGMapJctCtrl12processEventERK12CHBEventBase=0x081258d8 _ZN12CGMapJctCtrlC1EP13CGMapJctProxyhRK16CGMapWindowState=0x08125354 _ZTV12CGMapJctCtrl=0x093ebe1c _ZN17CGMapRgsHighlightD2Ev=0x08122068 _ZN17CGMapRgsHighlightC2EP13CGMapRgsProxy=0x08122050 _ZN14CGMapRgsClientD2Ev=0x08d263b8 _ZN14CGMapRgsClientC2Ev=0x08d26394 _ZN12CGMapRgsZoomD2Ev=0x08122038 _ZN12CGMapRgsZoomC2EP13CGMapRgsProxyP14CGMapRgsClient=0x08122320 _ZN14CGMapRgsWindow7setSizeERK10CGMapPoint=0x08122520 _ZN14CGMapRgsWindowD2Ev=0x08122144 _ZN14CGMapRgsWindowC2EP13CGMapRgsProxy=0x081222b4 _ZN12CGMapRgsCtrlD0Ev=0x0812218c _ZN12CGMapRgsCtrlD1Ev=0x0812223c _ZN12CGMapRgsCtrl12processEventERK12CHBEventBase=0x0812209c _ZN12CGMapRgsCtrlC1EP13CGMapRgsProxyhRK19CGMapWindowSettings=0x08122340 _ZTV12CGMapRgsCtrl=0x093ebbf0 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _Z10hbListCopyIfEvPT_PKS0_i=0x0811296c _Z10hbListCopyIdEvPT_PKS0_i=0x08124ec4 _Z10hbListCopyI16CGMapRestrictionEvPT_PKS1_i=0x08124630 _Z10hbListCopyI16CGMapObjectStateEvPT_PKS1_i=0x081243f0 _ZN7CHBListIfE6insertEiiPKf=0x08120f3c _ZN7CHBListIdE6insertEiiPKd=0x08124f24 _ZN7CHBListI16CGMapRestrictionE6insertEiiPKS0_=0x081246ac _ZN7CHBListI16CGMapObjectStateE6insertEiiPKS0_=0x08124450 _ZN13CGMap2DCamera14findScaleIndexEf=0x08124db0 _ZN13CGMap2DCamera13setScaleIndexEi=0x08124d18 _ZN13CGMap2DCamera7zoomOutEv=0x08124c14 _ZN13CGMap2DCamera6zoomInEv=0x08124bcc _ZN13CGMap2DCamera9transformERK13CGMapPositionS2_RKiS4_=0x08124b58 _ZN13CGMap2DCamera13setScaleTableERK7CHBListIfE=0x08125054 _ZdlPv=0x0807e414 _ZN11CGMap2DCtrlD0Ev=0x081238bc _ZN11CGMap2DCtrlD1Ev=0x08123998 _ZN11CGMap2DCtrlC1EP12CGMap2DProxyhRK15CGMap2DSettings=0x08123b40 _ZTV11CGMap2DCtrl=0x093ebca8 _ZN13CGMap2DClientD2Ev=0x08d2d168 _ZN13CGMap2DClientC2Ev=0x08d2d144 _ZN13CGMap2DCameraD2Ev=0x08123834 _ZN13CGMap2DCameraC2EP12CGMap2DProxy=0x08123ac4 _ZN11CGMap2DZoomD2Ev=0x0812266c _ZN11CGMap2DZoomC2EP12CGMap2DProxyP13CGMap2DClient=0x0812317c _ZN15CGMap2DViewportD2Ev=0x08122654 _ZN15CGMap2DViewportC2EP12CGMap2DProxyP13CGMap2DClient=0x081231f4 _ZN13CGMap2DWindowD2Ev=0x081230a8 _ZN13CGMap2DWindowC2EP12CGMap2DProxy=0x081230c8 _ZN13CGMapViewCtrlD2Ev=0x0804d544 _ZN13CGMapViewCtrlC2Eih=0x0811e550 _ZN11CGMap2DCtrl4zoomEti=0x08122c04 __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 _ZN16CGMapUpdateEventD1Ev=0x08126c6c _ZN16CGMapUpdateEventC1ERKS_=0x08126c7a _ZN16CGMapUpdateEventC1Eihii=0x08126c52 _ZN9CGMapAreaC1Ev=0x08d663f4 _ZN9CGMapAreaC1ERKS_=0x08d6642a _ZN14CGMapHighlightC1Ev=0x08d66ab4 _ZN11CGMapCameraD1Ev=0x0810f6c2 _ZN11CGMapCameraC1ERKS_=0x08d30ae8 _ZN13CGMap2DCamera8setScaleERKfRKi=0x08123478 _ZN13CGMap2DCamera12setZoomStateERKi=0x08122684 _ZN11CGMap2DCtrl9configureERK13CGMapViewportRK19CGMapCameraSettings=0x081237ac _ZN11CGMap2DCtrl13applySettingsEi=0x0812367c _ZN11CGMap2DCtrl14setVisibleAreaERK9CGMapArea=0x081235c0 _ZN11CGMap2DCtrl10moveCameraERK13CGMapPositionRKiRKs=0x08123504 _ZN11CGMap2DCtrl9highlightERK7CHBListI14CGMapHighlightE=0x08123410 _ZN11CGMap2DCtrl11setViewModeERKi=0x08123318 _ZNK11CGMap2DCtrl8dragAreaEv=0x081232e0 _ZN11CGMap2DCtrl11setHotPointERKtS1_=0x08122e10 _ZN11CGMap2DCtrl6scrollEiRK13CGMapPositionRKt=0x08122cdc _ZN11CGMap2DCtrl4zoomEij=0x08122c04 _ZN11CGMap2DCtrl17setScrollSettingsERK19CGMapScrollSettings=0x08122bbc _ZN11CGMap2DCtrl8selectAtEiiij=0x08122b2c _ZN11CGMap2DCtrl8hasLayerEjj=0x08122a4a _ZN11CGMap2DCtrl11layerFilterEj=0x0812293c _ZN11CGMap2DCtrl11setLanguageERKi=0x08122840 _ZN11CGMap2DCtrl10setEnabledEi=0x081227dc _ZN11CGMap2DCtrl10showLayersEi=0x08122798 _ZN11CGMap2DCtrl9setCenterERK16CGMapGeoPosition=0x08122734 _ZN11CGMap2DCtrl15setMaximumScaleERKf=0x081226bc _ZN7CHBListIfEixEi=0x081139e0 _ZNK7CHBListIfEixEi=0x08124e74 _ZN7CHBListIfEaSERKS0_=0x081152c8 _ZN7CHBListIdEC1Ev=0x08124b04 _ZN7CHBListIdED1Ev=0x08124b30 _ZN7CHBListIdE6appendERKd=0x08125038 _ZN7CHBListI14CGMapHighlightEixEi=0x081233d8 _ZNK7CHBListI14CGMapHighlightEixEi=0x081233d8 */
#define CGMAPAREA_FLAT_ORIGIN
#include "CGMap2DCtrl.h"

template <> float &CHBList<float>::operator[](int index);
template <> CGMapHighlight &CHBList<CGMapHighlight>::operator[](int index);
template <> const CGMapHighlight &CHBList<CGMapHighlight>::operator[](int index) const;

void CGMap2DCtrl::setMaximumScale(const float &scale)
{
    m_maximumScale = scale;
    if (m_maximumScale != 0.0f && !(m_camera.m_scale < m_maximumScale) && CGMap2DCamera::m_zoomState != 2) {
        m_proxy->setZoomState(2);
    }
}

void CGMap2DCtrl::setCenter(const CGMapGeoPosition &position)
{
    m_settings.m_position = position;
    m_proxy->setCenter(CGMapPosition(position.m_longitude, position.m_latitude));
    notifyMap(11);
}

void CGMap2DCtrl::showLayers(int isShown)
{
    if (isShown == 1)
        m_proxy->showLayers((CGMap2DClient *)this);
    else
        m_proxy->hideLayers((CGMap2DClient *)this);
}

void CGMap2DCtrl::setEnabled(int isEnabled)
{
    if (isEnabled == 1) {
        m_proxy->setEnabled(1);
        m_isEnabled = isEnabled;
    } else {
        m_proxy->setEnabled(0);
        m_isEnabled = isEnabled;
    }
}

void CGMap2DCtrl::setLanguage(const int &language)
{
    m_language = language;
    m_proxy->setLanguage(m_language);
}

void CGMap2DCtrl::selectAt(int x, int y, int radius, unsigned layers)
{
    m_proxy->selectAt((CGMap2DClient *)this, x, y, radius, layerFilter(layers), hasLayer(layers, 4));
}

void CGMap2DCtrl::setScrollSettings(const CGMapScrollSettings &settings)
{
    CGMap2DCamera::setScrollSettings(settings);
}

void CGMap2DCtrl::zoom(unsigned short direction, int speed)
{
    if (speed == 0) {
        m_proxy->zoom(direction, m_scrollSettings.m_interval, m_scrollSize.m_width, m_scrollSettings.m_step, m_scrollSettings.m_speed, m_scrollSettings.m_acceleration);
    } else {
        unsigned short step = (unsigned short)((float)speed * m_scrollSize.m_width / 1000.0);
        m_proxy->zoom(direction, m_scrollSize.m_width, m_scrollSize.m_width, step, 1.0, step);
    }
}

void CGMap2DCtrl::scroll(int angle, const CGMapPosition &target, const unsigned short &speed)
{
    if (speed == 0)
        m_proxy->scroll(target, angle, m_scrollSize.m_height, m_scrollSize.m_width, m_scrollSettings.m_interval, m_scrollSettings.m_speed, m_scrollSettings.m_acceleration);
    else {
        unsigned short height = speed * 1000 / m_scrollSize.m_width;
        m_proxy->scroll(target, 0, height, m_scrollSize.m_width, 0, 0.0, 0.0);
    }
}

void CGMap2DCtrl::setHotPoint(const unsigned short &x, const unsigned short &y)
{
    unsigned validX = x;
    unsigned validY = y;
    if (validX > 100)
        validX = 50;
    if (validY > 100)
        validY = 50;
    m_proxy->setHotPoint(validX, validY);
    m_settings.m_hotPoint = CGMapPoint(validX, validY);
    notifyMap(10);
}

CGMapDragArea CGMap2DCtrl::dragArea() const
{
    CGMapDragArea area;
    area.m_type = 1;
    area.m_left = m_viewport.m_visibleArea.origin().x();
    area.m_top = m_viewport.m_visibleArea.origin().y();
    area.m_right = m_viewport.m_visibleArea.origin().x() + m_viewport.m_visibleArea.width();
    area.m_bottom = m_viewport.m_visibleArea.origin().y() + m_viewport.m_visibleArea.height();
    return area;
}

void CGMap2DCtrl::setViewMode(const int &mode)
{
    if (mode == 4) {
        if (m_viewMode != 4) {
            m_proxy->setViewMode(2);
            m_proxy->dragArea(dragArea(), 1);
            m_isDragging = 1;
        }
    } else {
        if (m_isDragging == 1) {
            m_proxy->dragArea(dragArea(), 0);
            m_isDragging = 0;
        }
        m_proxy->setViewMode(mode);
    }
    m_viewMode = mode;
}

void CGMap2DCtrl::highlight(const CHBList<CGMapHighlight> &highlights)
{
    CGMapHighlight highlight;
    for (int i = 0; i < highlights.m_count; i++) {
        highlight = highlights[i];
        m_proxy->highlight(highlight, highlight.m_type, highlight.m_state);
    }
}

void CGMap2DCtrl::moveCamera(const CGMapPosition &center, const int &scaleIndex, const short &rotation)
{
    if (m_viewMode == 2 || m_viewMode == 3) {
        CGMapCamera camera(m_camera);
        camera.m_center = center;
        if (scaleIndex != -1 && m_scales.count() > scaleIndex)
            camera.m_scale = m_scales[scaleIndex];
        if (rotation != -1)
            camera.m_rotation = rotation;
        m_isMoving = 1;
        m_proxy->moveCamera((CGMap2DClient *)this, camera);
    }
}

void CGMap2DCtrl::setVisibleArea(const CGMapArea &area)
{
    CGMapArea empty;
    if (empty != area) {
        CGMapPoint first;
        CGMapPoint last;
        first.m_x = area.origin().x() - window().origin().x();
        first.m_y = area.origin().y() - window().origin().y();
        last.m_x = window().right() - (area.origin().x() + area.width());
        last.m_y = window().bottom() - (area.origin().y() + area.height());
        m_proxy->setInsets(first, last);
        m_viewport.m_visibleArea.setOrigin(area.origin().x(), area.origin().y());
        m_viewport.m_visibleArea.setWidth(area.width());
        m_viewport.m_visibleArea.setHeight(area.height());
    }
}

void CGMap2DCtrl::applySettings(int isDeferred)
{
    if (!isDeferred) {
        CGMap2DViewport::setViewport(m_viewport);
        setVisibleArea(CGMapArea(m_viewport.m_visibleArea));
        setViewMode(m_viewMode);
        CGMap2DCamera::setZoomState(CGMap2DCamera::m_zoomState);
        CGMap2DCamera::setScale(m_camera.m_scale, m_scaleIndex);
        setEnabled(m_isEnabled);
        setHotPoint(m_settings.m_hotPoint.x(), m_settings.m_hotPoint.y());
        setCenter(m_settings.m_position);
        setLanguage(m_language);
        m_proxy->setTilt(m_tilt);
        if (m_isRectPending == 1) {
            CGMap2DCamera::setCenter(m_camera.m_center);
            m_isRectPending = 0;
        }
        CGMap2DZoom::setZoomState(CGMap2DWindow::m_zoomState);
    }
    m_isConfigured = 1;
}

void CGMap2DCtrl::configure(const CGMapViewport &viewport, const CGMapCameraSettings &camera)
{
    m_viewport = viewport;
    m_settings = camera;
    if (m_isConfigured == 1) {
        m_isRectPending = 1;
        applySettings(0);
    }
}
