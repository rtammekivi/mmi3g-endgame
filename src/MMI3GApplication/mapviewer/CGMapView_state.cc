/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 _ZN15CMapPerspectiveC1Ev=0x08d314ec __fpscr_values=0x09a61230 */
#include "CHBTrace.h"
#include "CGMapView.h"

extern const CHBTraceInfo appearanceTrace __asm__("d_09d0d264");
extern const char appearanceFormat[] __asm__("s_09833fa0");
extern const char noTrafficStylesText[] __asm__("s_09833fb4");
extern const char unknownAppearanceText[] __asm__("s_09833fe8");

struct CMapPerspective {
    CMapPerspective();

    float m_angle;
    float m_tilt;
    float m_nearPlane;
    float m_farPlane;
    float m_range;
    float m_scale;
};

float squareRoot(float value) __asm__("FUN_08049788");

extern const CHBTraceInfo applyModeTrace __asm__("d_09d0d258");
extern const CHBTraceInfo jobFinishedTrace __asm__("d_09d0d2f4");
extern const char modeFormat[] __asm__("s_09833c3c");
extern const char pointUpText[] __asm__("s_09833c60");
extern const char targetUpText[] __asm__("s_09833c84");
extern const char changeSeparator[] __asm__("s_09833bbc");
extern const char *const changeNames[17] __asm__("d_09a5afd0");

static inline int isSamePosition(const CGMapPosition &first, const CGMapPosition &second)
{
    return first.m_x == second.m_x && first.m_y == second.m_y;
}

int CGMapView::takeChanges()
{
    int changes = 0;
    if (m_isCurrent) {
        changes = 16;
        m_isCurrent = 0;
    } else {
        if ((short)m_projection.camera().m_rotation != (short)m_drawnCamera.m_rotation || m_projection.distance() != m_drawnDistance)
            changes = 1;
        double scaleStep = m_projection.camera().m_scale - m_drawnCamera.m_scale;
        if (scaleStep < 0.0)
            changes |= 4;
        else if (scaleStep > 0.0)
            changes |= 2;
        if (!isSamePosition(m_projection.camera().m_center, m_drawnCamera.m_center))
            changes |= 8;
    }
    if (m_isResized) {
        changes |= 128;
        m_isResized = 0;
    }
    if (m_isPoiChanged) {
        changes |= 64;
        m_isPoiChanged = 0;
        updateMarkers(-1);
    }
    m_drawnCamera = m_projection.camera();
    m_drawnDistance = m_projection.distance();
    return changes;
}

static inline void appendText(CHBString &text, const char *part)
{
    if (part && *part)
        text += part;
}

CHBString CGMapView::changesText() const
{
    CHBString text;
    int isFirst = 1;
    int count = 17;
    for (int i = 0; i < count; i++) {
        if (m_drawing.m_changes & (1 << i)) {
            if (!isFirst)
                appendText(text, changeSeparator);
            else
                isFirst = 0;
            appendText(text, changeNames[i]);
        }
    }
    return text;
}

int CGMapView::updateZoomState(int mode, int isFixed)
{
    int state = m_options.zoomState();
    int zoomMode = m_options.m_zoomMode;
    if (m_projection.camera().m_scale > (float)m_styles.maximumScale())
        state = 4;
    else {
        if (isFixed) {
            zoomMode = mode;
            mode = 2;
        }
        switch (mode) {
        case 0:
            state = 1;
            break;
        case 1:
            state = 2;
            break;
        case 2:
            state = 3;
            break;
        }
    }
    int isChanged = 0;
    if (state != m_options.m_zoomState) {
        m_options.m_zoomState = state;
        isChanged = 1;
        m_client->zoomStateChanged(m_options.m_zoomState);
    }
    if (zoomMode != m_options.m_zoomMode) {
        m_options.m_zoomMode = zoomMode;
        isChanged = 1;
        m_client->zoomModeChanged(m_options.m_zoomMode);
    }
    return isChanged;
}

void CGMapView::transitionTo(const CGMapViewCamera &camera)
{
    if (m_transition.isRunning())
        m_transition.retarget(camera);
    else
        m_transition.start(m_camera.current(), camera, 100);
}

void CGMapView::updateViewport()
{
    if (m_viewMode.m_token.value() != CGMapRequestToken::None)
        showWindow();
    m_scrolling.setViewport(m_window, m_projection.viewport());
    const CGMapArea &viewport = m_projection.viewport();
    float x = viewport.width() * 0.5;
    float y = viewport.height() * 0.5;
    int diagonal = (int)(squareRoot(x * x + y * y) * 2.0 + 10.0);
    m_diagonal.set(diagonal);
    updateProjection();
}

void CGMapView::updatePerspective()
{
    CMapPerspective perspective;
    if (m_styles.findPerspective((unsigned)m_camera.current().m_scale, perspective))
        m_projection.setPerspective(perspective);
    else if (m_perspectives)
        m_projection.setPerspective(m_perspectives->find((unsigned)m_camera.current().m_scale));
}

void CGMapView::applyMode()
{
    CHBTrace trace(&applyModeTrace);
    trace.info(modeFormat, m_viewMode.m_mode, m_viewMode.m_orientation);
    switch (m_viewMode.m_mode) {
    case 0:
    case 4:
        m_camera.setProfile(4);
        break;
    case 1:
        switch (m_viewMode.m_orientation) {
        case 2:
        case 4:
            m_camera.setProfile(4);
            break;
        case 3:
            trace.warning(pointUpText);
            m_camera.setProfile(3);
            break;
        case 1:
            trace.warning(targetUpText);
            m_camera.setProfile(3);
            break;
        case 0:
            m_camera.setProfile(3);
            break;
        }
        break;
    case 3:
    case 5:
        m_camera.setProfile(2);
        break;
    case 2:
        m_camera.setProfile(1);
        break;
    }
}

void CGMapView::jobFinished(int isIncomplete)
{
    CHBTrace trace(&jobFinishedTrace);
    if (m_viewMode.m_token.value() == CGMapRequestToken::None)
        hbAssertFailed(1703, mapViewFile);
    m_viewMode.m_isIncomplete = isIncomplete;
    if (!m_isInterrupted) {
        showWindow();
        m_scrolling.requestDraw(m_window);
    } else
        drawingFinished();
}

void CGMapView::setAppearance(const int &flags)
{
    CHBTrace trace(&appearanceTrace);
    trace.info(appearanceFormat, flags);
    int kind = flags & 3;
    int style = 1;
    if (kind == 1) {
        style = 1;
    } else if (kind == 0) {
        style = 0;
    } else if (kind == 3) {
        if (m_styles.hasTrafficStyles())
            style = 2;
        else
            trace.info(noTrafficStylesText);
    } else {
        trace.info(unknownAppearanceText);
    }
    m_options.m_isTrafficVisible = (flags >> 3) & 1;
    if (style != m_options.m_style) {
        m_options.m_style = style;
        m_isResized = 1;
        contentChanged(0);
    }
}
