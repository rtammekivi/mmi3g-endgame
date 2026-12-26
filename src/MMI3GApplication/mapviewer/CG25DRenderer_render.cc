/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16SGGlobePixelRectC1Ev=0x080bbd60 _ZNK7CHBListIiEixEi=0x080d3950 _ZN7CHBListIiE6insertEiiPKi=0x0805f480 _ZN7CHBListIiE6resizeEiRKi=0x080774b0 */
#include "CG25DRenderer.h"
#include "CGGRTile.h"

extern const CHBTraceInfo traceRender __asm__("d_09d8a358");
extern const char textTileCount[] __asm__("s_09a0c7a0");
extern const char textOpenGL[] __asm__("s_09a0c678");
extern int rendererFlags __asm__("d_09a5f68c");

enum { TurnChange = 1, MoveChange = 8, NoTiles = 2, FadeModes = 22 };

template <> const int &CHBList<int>::operator[](int index) const;
template <> void CHBList<int>::insert(int index, int count, const int *values);
template <> void CHBList<int>::resize(int count, const int &fill);

static inline void append(CHBList<int> &list, const int &value)
{
    list.insert(list.count(), 1, &value);
}

static inline CScreenPoint operator-(const SGGlobePoint &a, const SGGlobePoint &b)
{
    return CScreenPoint(a.m_x - b.m_x, a.m_y - b.m_y);
}

int CG25DRenderer::render(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera *camera, int, int isForced, SGGlobeStyles *styles)
{
    CHBTrace trace(&traceRender);
    trace.info(textTileCount, count);
    m_tileCount = 0;
    m_styles = styles;
    if (styles) {
        m_heading = styles->m_camera.pose().heading();
        m_mapStyle = styles->m_mapStyle;
    }
    const double *matrix = camera->viewMatrix();
    double scale = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    unsigned changes = 0;
    if (styles)
        changes = styles->m_mode;
    m_skyScale = camera->distance();
    if (camera->pose().heading() != m_projection.pose().heading())
        changes |= TurnChange;
    if (camera->distance() == m_skyScale && m_fade) {
        cycleFade(0);
        m_isFading = 1;
    } else {
        m_isFading = 0;
    }
    if (styles && styles->m_mode & FadeModes)
        cycleFade(1);
    CScreenPoint offset = camera->pose().pixel() - m_projection.pose().pixel();
    {
        CScreenPoint tileSize(0, 0);
        if (offset.m_x || offset.m_y)
            changes |= MoveChange;
        if (m_textureScale > scale * 1.01f || m_textureScale < scale * 0.99f) {
            m_textureScale = scale;
            m_naming.m_bufferedRect = SGGlobePixelRect();
            int size = (int)(m_tiles.tileSize() / m_textureScale);
            tileSize.m_x = size;
            tileSize.m_y = size;
            m_tiles.setTileSize(tileSize);
        } else if (isForced) {
            m_tiles.invalidate();
        }
    }
    setCamera(camera);
    bool isMissing = 0;
    m_3648 = count;
    m_visibleTiles.resize(0, 0);
    if (tiles) {
        for (unsigned i = 0; i < count; i++) {
            append(m_visibleTiles, (int)tiles[i]);
            if (tiles[i] && !tiles[i]->m_68)
                isMissing = true;
        }
    }
    {
        CGMemTrackerScope scope(textOpenGL);
        m_context.m_device->m_mutex.lock();
        m_context.m_surface->prepare(m_context.m_device->m_size);
        int configuration = (*m_configurations)[0];
        m_context.m_surface->setConfiguration(configuration);
        m_store.restore();
        m_context.m_surface->resetConfiguration();
        m_context.m_device->m_mutex.unlock();
        renderTextures();
        m_isAreaChanged = 0;
    }
    m_naming.m_hasMissingTiles = m_naming.m_hasMissingTiles || isMissing;
    m_naming.m_changes |= changes;
    m_naming.m_isRedrawNeeded = m_naming.m_isRedrawNeeded || isMissing;
    if (!m_tileCount) {
        if (tiles && !((rendererFlags & NoTiles) > 0))
            doNaming(tiles, count, offset);
    }
    m_isRendering = 0;
    return 1;
}
