/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 __fpscr_values=0x09a61230 */
#include "CGMapView.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mapViewFile[] __asm__("s_09833bcc");

void CGMapView::contentChanged(int isCurrent)
{
    m_isCurrent = isCurrent;
    m_drawing.m_changes |= ChangedContent;
    update();
}

void CGMapView::setOption(int option, int isEnabled)
{
    if (isEnabled)
        m_options.m_enabled |= option;
    else
        m_options.m_enabled &= ~option;
    if (option == 1) {
        m_client->m_isEnabled = isEnabled;
        contentChanged(0);
    }
}

void CGMapView::selectPoi(int id)
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    int isChanged = scene.m_pois.select(id);
    scene.unlockScene();
    if (isChanged)
        contentChanged(0);
}

void CGMapView::clearFlags()
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    int isChanged = scene.m_markers.clearFlags();
    scene.unlockScene();
    if (isChanged)
        contentChanged(0);
}

void CGMapView::clearRoutes()
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    int isChanged = scene.m_markers.clearRoutes();
    scene.unlockScene();
    if (isChanged)
        contentChanged(0);
}

void CGMapView::setMarkerPriority(int id, int priority)
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    int isChanged = scene.m_markers.setPriority(priority, id);
    scene.unlockScene();
    if (isChanged)
        contentChanged(0);
}

void CGMapView::clearTraffic()
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    int isChanged = scene.m_markers.clearTraffic();
    scene.unlockScene();
    if (isChanged)
        contentChanged(0);
}

void CGMapView::clearMarkers()
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    int isChanged = scene.m_markers.clearAll();
    scene.unlockScene();
    if (isChanged)
        contentChanged(0);
}

void CGMapView::setMarkerStyle(int id, int style)
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    int isChanged = scene.m_markers.setStyle(style, id);
    scene.unlockScene();
    if (isChanged)
        contentChanged(0);
}

void CGMapView::setQuality(const int &quality)
{
    if (m_options.m_quality != quality) {
        m_options.m_quality = quality;
        m_isUserMotion = 1;
        contentChanged(1);
    }
}

void CGMapView::setMapMode(const int &mode)
{
    m_startCamera = m_camera.camera();
    CGMapViewCamera camera(m_startCamera);
    m_projection.setCamera(mode, camera, 15);
    m_camera.moveTo(camera, 0, 1);
    contentChanged(0);
}

void CGMapView::removeMarker(const int &id)
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    scene.m_markers.remove(id);
    scene.unlockScene();
    contentChanged(0);
}

void CGMapView::insertMarker(const int &id, int request, int type)
{
    CGMapScene &scene = m_scene;
    scene.lockScene();
    scene.m_markers.insert(id, request, type);
    scene.unlockScene();
    contentChanged(0);
}

void CGMapView::highlightMarker(int id, int state)
{
    CGMapScene &scene = m_scene;
    void *selection = m_selection;
    scene.lockScene();
    int isChanged = scene.m_markers.highlight(id, state, selection);
    scene.unlockScene();
    if (isChanged) {
        m_isSelectionChanged = 1;
        contentChanged(0);
    }
}

void CGMapView::areaChanged()
{
    if (m_window.isValid()) {
        m_drawing.m_changes |= ChangedArea;
        update();
    }
}

static inline bool operator==(const CGMapPoint &left, const CGMapPoint &right)
{
    return left.m_x == right.m_x && left.m_y == right.m_y;
}

void CGMapView::setArea(const CGMapPoint &size, const CGMapPoint &offset)
{
    if ((int)(m_projection.size() == size) <= 0 || (int)(m_projection.offset() == offset) <= 0) {
        m_projection.setArea(size, offset);
        m_drawing.m_changes |= ChangedArea;
        update();
    }
}

void CGMapView::hidePois(const int &id)
{
    if (m_scene.hidePois(id, 32)) {
        m_isPoiChanged = 1;
        m_drawing.m_changes |= ChangedArea;
        update();
    }
}

void CGMapView::styleChanged()
{
    m_drawing.m_changes |= ChangedStyle;
    if (m_window.isValid())
        update();
}

void CGMapView::orderChanged()
{
    m_drawing.m_changes |= ChangedOrder;
    if (m_window.isValid())
        update();
}

void CGMapView::setMarkerDensity(int density)
{
    m_scene.setDensity(density);
}

void CGMapView::stopRotation()
{
    if (m_startCamera.m_scale != 0.0f) {
        m_camera.moveTo(m_startCamera, 0, 1);
        m_startCamera.m_scale = 0.0f;
        contentChanged(0);
    }
}

void CGMapView::setMarkerPosition(const int &id, int position)
{
    if (!m_window.m_surface) {
        hbAssertFailed(905, mapViewFile);
        return;
    }
    m_scene.setPosition(id, position, m_window.m_surface->scale());
}
