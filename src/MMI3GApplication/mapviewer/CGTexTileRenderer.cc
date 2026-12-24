/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV17CGTexTileRenderer=0x09a0e2d0 _ZN17CGTexTileRendererC1EP15CGOpenGLContextiP15CGOpenGLSurface=0x09323b64 _ZN10CGTileAreaC1Ev=0x080bbd60 _ZN10CGTileAreaC1ERK11CGTilePointS2_=0x080bc2a0 _ZN17CGTextureTileListC1Ev=0x093232ac _ZN15CGTileIndexListC1Ei=0x080728b0 __sdivsi3_i4=0x08048e3c */
#include "CGTexTileRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceGetBorderSize __asm__("d_09d8a63c");
extern const char s_borderSize[] __asm__("s_09a0e2f8");
extern const CGTilePoint noTilePosition __asm__("d_09d8a624");

int CGTextureTile::isUsed() const
{
    return (m_flags.m_flags & 9) != 0;
}

int CGTexTileRenderer::getBorderSize() const
{
    CHBTrace trace(&traceGetBorderSize);
    int size = 1;
    if (m_borderBits > 0)
        size <<= m_borderBits;
    trace.info(s_borderSize, m_borderBits, size);
    return size;
}

int CGTexTileRenderer::floorDivide(int value, int size)
{
    if (size > 0)
        return value >= 0 ? value / size : (value - size + 1) / size;
    return 0;
}

CGTilePoint CGTexTileRenderer::tileAt(const CGTilePoint &point) const
{
    const CGTileSize &size = m_tileSize;
    return CGTilePoint(floorDivide(point.m_x, size.m_width), floorDivide(point.m_y, size.m_height));
}

CGTileSize CGTexTileRenderer::tileSize() const
{
    return m_tileSize;
}

int CGTexTileRenderer::tileIndex(const CGTilePoint &tile) const
{
    CGTilePoint cell = tile - m_firstTile + m_gridOrigin;
    if (cell.m_x >= m_gridSize)
        cell.m_x -= m_gridSize;
    if (cell.m_y >= m_gridSize)
        cell.m_y -= m_gridSize;
    int index = -1;
    if (cell.m_x >= 0 && cell.m_x < m_gridSize && cell.m_y >= 0 && cell.m_y < m_gridSize)
        index = cell.m_y * m_gridSize + cell.m_x;
    return index;
}

CGTexTileRenderer::CGTexTileRenderer(CGOpenGLContext *context, int, CGOpenGLSurface *surface)
    : m_context(context), m_contentRenderer(0), m_surface(surface), m_textureSize(256), m_nextTile(0), m_maxTiles(70),
      m_gridSize(40), m_grid(m_gridSize * m_gridSize), m_borderBits(0), m_borderTexture(0), m_state(0), m_isStarted(0),
      m_isInitialized(0)
{
}

void CGTexTileRenderer::releaseTextures()
{
    lockSurface(&m_surface->m_lock);
    makeCurrent(m_context, m_surface);
    {
        CGOpenGLScope scope;
        deleteBufferTextures();
        releaseCurrent(m_context);
        m_isStarted = 0;
        unlockSurface(&m_surface->m_lock);
    }
}

void CGTexTileRenderer::releasePendingTextures()
{
    if (m_isInitialized) {
        CGOpenGLScope scope;
        deleteBufferTextures();
        m_isInitialized = 0;
    }
}

int CGTexTileRenderer::findFreeTile() const
{
    for (int i = 0; i < m_tiles.count(); i++) {
        if (m_tiles.at(i).m_flags.isLocked() && m_tiles.at(i).m_flags.isFree())
            return i;
    }
    return -1;
}

void CGTexTileRenderer::resetTile(int index)
{
    m_tiles.at(index).m_area = CGTileArea(noTilePosition, CGTilePoint());
    m_tiles.at(index).m_flags.reset(-1);
}

void CGTexTileRenderer::recreateTextures()
{
    lockSurface(&m_surface->m_lock);
    makeCurrent(m_context, m_surface);
    {
        CGOpenGLScope scope;
        createBufferTextures();
        releaseCurrent(m_context);
        unlockSurface(&m_surface->m_lock);
    }
}
