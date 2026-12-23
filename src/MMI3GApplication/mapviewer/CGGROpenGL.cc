/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SGGRColorC1Effff=0x08cf9324 */
#include "CGGROpenGL.h"

extern const CHBTraceInfo traceBeginTile __asm__("d_09d897dc");
extern const CHBTraceInfo traceAddArea __asm__("d_09d897c4");
extern const CHBTraceInfo traceAddPolyline __asm__("d_09d89878");
extern const CHBTraceInfo traceAddPrimitive __asm__("d_09d8986c");
extern const CHBTraceInfo traceEndTile __asm__("d_09d897d0");
extern const CHBTraceInfo traceEndNewTile __asm__("d_09d89884");
extern const CHBTraceInfo traceSwitchRenderer __asm__("d_09d897ac");
extern const CHBTraceInfo traceUnhighlight __asm__("d_09d89788");
extern const CHBTraceInfo traceHighlight __asm__("d_09d8977c");
extern const CHBTraceInfo traceTouch __asm__("d_09d89770");
extern const CHBTraceInfo traceDraw __asm__("d_09d897f4");
extern const CHBTraceInfo traceIgnore __asm__("d_09d897b8");
extern const char fileCGGROpenGL[] __asm__("d_09a070a0");
extern const char textBeginTile[] __asm__("s_09a07294");
extern const char textInvalidate[] __asm__("s_09a072b8");
extern const char textAddArea[] __asm__("s_09a072cc");
extern const char textAddPolyline[] __asm__("s_09a0721c");
extern const char textAddPrimitive[] __asm__("s_09a0724c");
extern const char textEndTile[] __asm__("s_09a072f0");
extern const char textEndNewTile[] __asm__("s_09a07268");
extern const char textStopJobs[] __asm__("s_09a071b8");
extern const char textUnhighlight[] __asm__("s_09a07314");
extern const char textHighlight[] __asm__("s_09a07364");
extern const char textTouch[] __asm__("s_09a073b8");
extern const char textIgnore[] __asm__("s_09a074dc");

enum { LowestPriority = 0x7fffffff };

int CGGROpenGL::isVisible(int level, int tile)
{
    CGGRLock lock(m_mutex);
    if (m_renderer)
        return m_renderer->isVisible(level, tile);
    return 1;
}

void CGGROpenGL::beginTile(CGGRTile *tile)
{
    CHBTrace trace(&traceBeginTile);
    trace.info(textBeginTile);
    CGGRLock lock(m_mutex);
    if (m_tile)
        hbAssertFailed(1138, fileCGGROpenGL);
    m_tile = tile;
    trace.info(textInvalidate);
    if (m_renderer)
        m_renderer->invalidate();
    if (m_tile)
        m_tile->releaseJobs();
}

void CGGROpenGL::addArea(const CHBList<TGeometryPoint> &points, const CGGRAreaStyle *style, unsigned priority)
{
    CHBTrace trace(&traceAddArea);
    trace.info(textAddArea);
    CGGRLock lock(m_mutex);
    if (!m_tile)
        hbAssertFailed(1179, fileCGGROpenGL);
    if (style)
        m_tile->addArea(points, style, priority);
}

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

void CGGROpenGL::addPolyline(const CHBList<TGeometryPoint> &points, const CGGRLineStyle *style)
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceAddPolyline);
    trace.info(textAddPolyline, points.count(), style);
    if (!m_tile)
        hbAssertFailed(744, fileCGGROpenGL);
    if (points.count() <= 1)
        hbAssertFailed(745, fileCGGROpenGL);
    if (isSet(m_tile) & isSet(style))
        m_tile->addPolyline(points, style, LowestPriority);
}

void CGGROpenGL::addPrimitive(int type, const CGGRPolygon &polygon, unsigned color)
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceAddPrimitive);
    trace.info(textAddPrimitive);
    if (!m_tile)
        hbAssertFailed(763, fileCGGROpenGL);
    if ((int)polygon.m_pointCount <= 2)
        hbAssertFailed(764, fileCGGROpenGL);
    m_tile->addPolygon(type, &polygon, color, LowestPriority);
}

void CGGROpenGL::endTile()
{
    CHBTrace trace(&traceEndTile);
    trace.info(textEndTile);
    CGGRLock lock(m_mutex);
    if (!m_tile)
        hbAssertFailed(1193, fileCGGROpenGL);
    m_tile->sortJobs();
    if (trace.isEnabled(8)) {
        const CGGRTile *tile = m_tile;
        if (tile->hasJobs()) {
            tile->drawBounds(&m_painter, SGGRColor(0.0f, 0.0f, 1.0f, 1.0f), 1);
            m_hasBounds = 1;
        }
    }
    m_tile = 0;
}

void CGGROpenGL::endNewTile()
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceEndNewTile);
    trace.info(textEndNewTile);
    if (!m_tile)
        hbAssertFailed(777, fileCGGROpenGL);
    if (m_renderer) {
        m_renderer->add(m_tile);
        if (trace.isEnabled(8)) {
            const CGGRTile *tile = m_tile;
            if (tile->hasJobs()) {
                tile->drawBounds(&m_painter, SGGRColor(0.0f, 0.0f, 1.0f, 1.0f), 1);
                m_hasBounds = 1;
            }
        }
    }
    m_tile = 0;
}

void CGGROpenGL::switchRenderer()
{
    CHBTrace trace(&traceSwitchRenderer);
    if (m_isStarted) {
        if (m_renderer)
            m_renderer->start();
        m_isStarted = 0;
    } else if (m_lastRenderer != m_renderer) {
        trace.info(textStopJobs);
        if (m_flatRenderer)
            m_tileCache.release();
        while (m_releasedTiles)
            m_releasedTiles->release();
        if (m_lastRenderer)
            m_lastRenderer->stop();
        if (m_renderer)
            m_renderer->start();
    }
    m_lastRenderer = m_renderer;
}

void CGGROpenGL::unhighlight(CGGRTile *tile, int index, int color)
{
    CHBTrace trace(&traceUnhighlight);
    trace.info(textUnhighlight, tile, index, color);
    CGGRLock lock(m_mutex);
    trace.info(textInvalidate);
    if (m_renderer)
        m_renderer->invalidate();
    if (!tile)
        hbAssertFailed(1222, fileCGGROpenGL);
    else
        tile->unhighlight(index, color, this);
}

void CGGROpenGL::highlight(CGGRTile *tile, int index, int color)
{
    CHBTrace trace(&traceHighlight);
    trace.info(textHighlight, tile, index, color);
    CGGRLock lock(m_mutex);
    trace.info(textInvalidate);
    if (m_renderer)
        m_renderer->invalidate();
    if (!tile)
        hbAssertFailed(1241, fileCGGROpenGL);
    else
        tile->highlight(index, color, this);
}

void CGGROpenGL::touch(int tile, int index, const SGGRPosition &position, int mode)
{
    CHBTrace trace(&traceTouch);
    int x = position.m_x, y = position.m_y;
    trace.info(textTouch, tile, index, x, y, mode);
    CGGRLock lock(m_mutex);
    if (m_renderer)
        m_renderer->touch(tile, index, position, mode);
}

void CGGROpenGL::setData(const CGGRTileData &data, SGGRMapStyles *styles)
{
    CGGRLock lock(m_mutex);
    if (!m_tile)
        hbAssertFailed(1350, fileCGGROpenGL);
    m_tile->setData(data, styles);
}

int CGGROpenGL::draw(int a, int b, int c, int d)
{
    CHBTrace trace(&traceDraw);
    return m_surface.draw(a, b, c, d);
}

void CGGROpenGL::drawText(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    if (m_renderer)
        m_renderer->drawText(a, b, c, d, e, f, g, h, i, j);
}

void CGGROpenGL::drawIcon(int a, int b, int c, int d, int e)
{
    if (m_renderer)
        m_renderer->drawIcon(a, b, c, d, e);
}

void CGGROpenGL::drawImage(int a, int b, int c, int image)
{
    if (m_renderer)
        m_renderer->drawImage(a, b, c, image);
}

void CGGROpenGL::drawShape(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    if (m_renderer)
        m_renderer->drawShape(a, b, c, d, e, f, g, h, i);
}

CGGRRenderer *CGGROpenGL::renderer(int type) const
{
    CGGRRenderer *renderer = 0;
    switch (type) {
    case 1:
    case 512:
        renderer = m_flatRenderer;
        break;
    case 2:
    case 32:
    case 64:
    case 128:
    case 256:
        renderer = m_perspectiveRenderer;
        break;
    case 4:
        renderer = m_detailRenderer;
        break;
    case 8:
        renderer = m_globeRenderer;
        break;
    }
    return renderer;
}

void CGGROpenGL::finishSurfaces()
{
    for (int i = 0; i < m_surfaceCount; i++)
        m_surface.finish();
    m_semaphore.signal();
}

void CGGROpenGL::ignore(int, const SGGRPosition &position, int value)
{
    CHBTrace trace(&traceIgnore);
    int x = position.m_x, y = position.m_y;
    trace.info(textIgnore, x, y, value);
}
