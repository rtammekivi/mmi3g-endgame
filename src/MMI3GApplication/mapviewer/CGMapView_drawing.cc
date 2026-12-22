/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMapView.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int vectorMapCacheFlush(void *cache) __asm__("FUN_08d4f5a4");

extern const char mapViewFile[] __asm__("s_09833bcc");
extern const char drawnChangesFormat[] __asm__("s_09833eb8");
extern const char incompleteText[] __asm__("s_09834020");
extern const CHBTraceInfo drawingFinishedTrace __asm__("d_09d0d2a0");

struct CGMapPoiCategory {
    int m_reserved[2];
    int m_kind;
};

const CGMapPoiCategory *findPoiCategory(const int &category, int isRequired) __asm__("FUN_08d35840");

void CGMapView::setStyle(const int &style)
{
    CGMapPoiLayer &pois = m_scene.pois();
    int count = 20;
    if (style > 0) {
        if (findPoiCategory(style, 0)->m_kind == 3)
            count = 8;
    } else {
        count = 28;
    }
    if (pois.hide(style, count)) {
        m_isPoiChanged = 1;
        m_drawing.m_changes |= ChangedArea;
        update();
    }
}

int CGMapView::setWindowSize(const unsigned short &width, const unsigned short &height)
{
    int isChanged = 0;
    unsigned short &windowWidth = m_window.m_width;
    if (windowWidth != width || m_window.m_height != height) {
        windowWidth = width;
        m_window.m_height = height;
        updateProjection();
        carPositionChanged();
        isChanged = 1;
        if (m_mode == 1)
            m_isUserMotion = 1;
    }
    return isChanged;
}

static inline bool isSameSize(const CGMapPoint &left, const CGMapPoint &right)
{
    return left.m_x == right.m_x && left.m_y == right.m_y;
}

void CGMapView::setViewport(const CGMapArea &area, int isFinal)
{
    bool isMoved = false;
    if (area.m_origin.m_x != m_projection.viewport().m_origin.m_x || area.m_origin.m_y != m_projection.viewport().m_origin.m_y)
        isMoved = true;
    bool isResized = !isSameSize((const CGMapPoint &)area.m_width, (const CGMapPoint &)m_projection.viewport().m_width);
    if (isFinal)
        stopScrolling(2);
    if (isMoved || isResized) {
        m_projection.setViewport(area);
        updateProjection();
        if (isMoved)
            m_drawing.m_changes |= ChangedWindow;
        if (isResized)
            m_drawing.m_changes |= ChangedSize;
    }
    update();
}

void CGMapView::setEnabled(int isEnabled, int isUserMotion)
{
    if (isUserMotion)
        stopScrolling(1);
    int wasEnabled = m_drawing.m_flags & CGMapDrawing::Enabled;
    if (wasEnabled != isEnabled) {
        if (!wasEnabled)
            m_drawTimer.stop();
        m_drawing.m_changes |= 1;
        if (!isEnabled)
            m_drawing.m_flags &= ~CGMapDrawing::Enabled;
        else
            m_drawing.m_flags |= CGMapDrawing::Enabled;
        if (isEnabled) {
            if (isUserMotion)
                m_isUserMotion = 1;
        }
        update();
    } else if (isUserMotion) {
        m_drawing.m_changes |= 1;
        if (isEnabled)
            m_isUserMotion = 1;
        update();
    }
}

void CGMapView::show(int isVisible, int isAnimated)
{
    if (m_drawing.isSet(CGMapDrawing::Visible) == isVisible) {
        hbAssertFailed(1743, mapViewFile);
        return;
    }
    if (isAnimated) {
        stopScrolling(5);
        m_isUserMotion = 1;
        m_drawState = 4;
        m_drawing.m_changes |= 0x10000;
    }
    if (isVisible)
        m_drawing.m_flags |= CGMapDrawing::Visible;
    else
        m_drawing.m_flags &= ~CGMapDrawing::Visible;
    if (m_drawing.isSet(CGMapDrawing::Visible)) {
        m_drawing.m_changes |= ChangedArea;
        update();
    }
}

void CGMapView::drawingFinished()
{
    CHBTrace trace(&drawingFinishedTrace);
    trace.info(drawnChangesFormat, m_drawing.m_drawnChanges);
    m_drawing.m_isDrawing = 0;
    for (int i = 0; i < layers().m_count; i++)
        layers()[i]->drawn(m_drawing.m_drawnChanges);
    m_scrolling.drawingFinished();
    if (m_drawing.m_flags & CGMapDrawing::Enabled) {
        if (m_viewMode.m_isIncomplete > 0) {
            trace.info(incompleteText);
            if (!m_drawing.m_changes && !m_isAnimating) {
                int state = m_viewMode.m_isIncomplete;
                m_drawTimer.start(state);
            }
        }
        vectorMapCacheFlush(m_cache);
    }
    update();
}
