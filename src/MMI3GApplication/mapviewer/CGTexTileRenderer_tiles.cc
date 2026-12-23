/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CGTileAreaC1Ev=0x080bbd60 _ZN10CGTileAreaC1ERK11CGTilePointS2_=0x080bc2a0 _ZN10CGTileAreaC1ERKS_=0x08121ba0 _ZN13CGTextureTileC1Ev=0x09323268 _ZN12CGTileBoundsC1Ev=0x080cd118 glViewport=0x0804a3ac glMatrixMode=0x0804a0d4 glLoadIdentity=0x0804b3f8 glDisable=0x08049ff4 glEnableClientState=0x080499d4 glDepthMask=0x0804a064 glShadeModel=0x0804c930 glGetError=0x0804b28c glGenTextures=0x0804922c glDeleteTextures=0x0804b2c4 glBindTexture=0x0804c1a4 glCopyTexImage2D=0x08049d00 _ZGVZN17CGTexTileRenderer20createBufferTexturesEvE6format=0x09d8a6c8 _ZZN17CGTexTileRenderer20createBufferTexturesEvE6format=0x09d8a6d4 */
#include "CGTexTileRenderer.h"
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" {
float roundDown(float value) __asm__("FUN_0804cde4");
void glViewport(int x, int y, int width, int height);
void glMatrixMode(unsigned mode);
void glLoadIdentity(void);
void glDisable(unsigned capability);
void glEnableClientState(unsigned array);
void glDepthMask(unsigned char flag);
void glShadeModel(unsigned mode);
int glGetError(void);
void glGenTextures(int count, unsigned *textures);
void glGetIntegerv(unsigned name, int *values) __asm__("FUN_0804b2c4");
void glBindTexture(unsigned target, unsigned texture);
void glCopyTexImage2D(unsigned target, int level, unsigned format, int x, int y, int width, int height, int border);
}

void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far)
    __asm__("FUN_08cf927c");
void disableTextures(CGOpenGLContext *context) __asm__("FUN_08d0e050");

extern const CHBTraceInfo traceInit __asm__("d_09d8a6b4");
extern const CHBTraceInfo traceUpdate __asm__("d_09d8a684");
extern const CHBTraceInfo traceGetTexTile __asm__("d_09d8a648");
extern const CHBTraceInfo traceGetFreeBufferTexture __asm__("d_09d8a630");
extern const CHBTraceInfo traceCreateBufferTextures __asm__("d_09d8a6a8");
extern const char textInitializing[] __asm__("s_09a0e5ec");
extern const char textSurfaceError[] __asm__("s_09a0e60c");
extern const char textResettingPrefetched[] __asm__("s_09a0e34c");
extern const char textGettingTile[] __asm__("s_09a0e4e0");
extern const char textNotTile[] __asm__("s_09a0e514");
extern const char textRectangle[] __asm__("s_09a0e4a8");
extern const char textResettingTile[] __asm__("s_09a0e4c4");
extern const char textRecreating[] __asm__("s_09a0e368");
extern const char textBeforeGenError[] __asm__("s_09a0e380");
extern const char textAfterGenError[] __asm__("s_09a0e3c4");
extern const char textBeforeBindError[] __asm__("s_09a0e408");
extern const char textAfterBindError[] __asm__("s_09a0e458");
extern const char textInternalFormat[] __asm__("s_09a0e31c");
extern const CGTextureTile noTile __asm__("d_09d8a60c");

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

void CGTexTileRenderer::begin(const CGTileArea &viewport)
{
    makeCurrent(m_context, m_surface);
    m_isStarted = 1;
    glViewport(viewport.left(), viewport.top(), viewport.size().width(), viewport.size().height());
    glMatrixMode(0x1701);
    glLoadIdentity();
    setOrthogonalProjection(viewport.left(), viewport.right(), viewport.top(), viewport.bottom(), -1.0f, 1.0f);
    glMatrixMode(0x1700);
    glLoadIdentity();
    disableTextures(m_context);
    glDisable(0xb44);
    glDisable(0xbe2);
    glEnableClientState(0x8074);
    glDisable(0xb71);
    glDepthMask(0);
    glShadeModel(0x1d00);
}

int CGTexTileRenderer::getFreeBufferTexture(int mayReset)
{
    CHBTrace trace(&traceGetFreeBufferTexture);
    int index;
    for (index = m_nextTile; index < m_tiles.count(); index++) {
        if (m_tiles[index].m_flags.m_flags == 0) {
            m_nextTile = index + 1;
            return index;
        }
    }
    for (index = 0; index < m_nextTile; index++) {
        if (m_tiles[index].m_flags.m_flags == 0) {
            m_nextTile = index + 1;
            return index;
        }
    }
    if (!mayReset) {
        index = -1;
    } else {
        index = findFreeTile();
        if (index >= 0) {
            trace.info(textResettingPrefetched, index);
            resetTile(index);
        }
    }
    return index;
}

void CGTexTileRenderer::init()
{
    CHBTrace trace(&traceInit);
    trace.info(textInitializing);
    lockSurface(&m_surface->m_lock);
    makeCurrent(m_context, m_surface);
    int error = glGetError();
    if (error)
        trace.error(textSurfaceError, error);
    for (int i = 0; i < m_gridSize * m_gridSize; i++)
        m_grid.append(-1);
    CGTextureTile tile;
    m_tiles.resize(m_maxTiles, tile);
    releaseCurrent(m_context);
    unlockSurface(&m_surface->m_lock);
    m_isInitialized = 1;
}

int CGTexTileRenderer::isVisible(const CGTilePoint &corner, const CGTileVector *corners, const CGTileVector *normals,
                                 float radius) const
{
    int isInside = 0;
    if (int hasPoints = (corners != 0) & (normals != 0)) {
        isInside = 1;
        CGTileVector center(corner.m_x + m_tileSize.m_width * 0.5f, corner.m_y + m_tileSize.m_height * 0.5f);
        for (int i = 0; i <= 3; i++) {
            CGTileVector offset = center - corners[i];
            if (offset * normals[i] < -radius) {
                isInside = 0;
                break;
            }
        }
    }
    return isInside;
}

const CGTextureTile &CGTexTileRenderer::getTexTile(const CGTilePoint &tile) const
{
    CHBTrace trace(&traceGetTexTile);
    int index = tileIndex(tile);
    if (index >= 0 && m_grid[index] >= 0) {
        CGTilePoint position = tileAt(m_tiles[m_grid[index]].m_area.m_corner);
        if (position == tile) {
            trace.info(textGettingTile, m_grid[index], tile.x(), tile.y(), index,
                       m_tiles[m_grid[index]].m_flags.m_flags);
            return m_tiles[m_grid[index]];
        }
    }
    do {
        trace.info(textNotTile, tile.x(), tile.y(), index);
    } while (0);
    return noTile;
}

void CGTexTileRenderer::update(const CGTileArea &area)
{
    CHBTrace trace(&traceUpdate);
    CGTilePoint first = tileAt(CGTilePoint(area.left(), area.top()));
    CGTilePoint last = tileAt(area.end());
    CGTileArea tiles(first, CGTilePoint(last.m_x - first.m_x + 1, last.m_y - first.m_y + 1));
    CGTileArea visible(m_viewArea);
    visible.moveBy(CGTilePoint(m_gridSize, m_gridSize));
    visible.setWidth(visible.width() + 2 * m_gridSize);
    visible.setHeight(visible.height() + 2 * m_gridSize);
    tiles.intersect(visible);
    trace.info(textRectangle, area.left(), area.bottom(), area.right(), area.top());
    for (int y = tiles.m_corner.m_y; y < tiles.bottom(); y++) {
        for (int x = tiles.m_corner.m_x; x < tiles.right(); x++) {
            int index = findTile(CGTilePoint(x, y));
            CGTilePoint position(x * m_tileSize.m_width, y * m_tileSize.m_height);
            if (index >= 0 && m_tiles[index].m_area.m_corner == position) {
                trace.info(textResettingTile, index, x, y);
                resetTile(index);
                int cell = tileIndex(CGTilePoint(x, y));
                if (cell >= 0)
                    m_grid[cell] = -1;
            }
        }
    }
}

void CGTexTileRenderer::setView(const CGTileVector *corners, const CGTileVector *borders)
{
    if (int hasPoints = (corners != 0) & (borders != 0)) {
        CGTileBounds bounds;
        for (int i = 0; i <= 3; i++) {
            bounds.extendTo(CGTileVector(corners[i].x(), corners[i].y()));
            bounds.extendTo(CGTileVector(borders[i].x(), borders[i].y()));
        }
        int x = (int)roundDown(bounds.m_first.x() / m_tileSize.width());
        int y = (int)roundDown(bounds.m_first.y() / m_tileSize.height());
        m_viewArea.setCorner(CGTilePoint(x, y));
        float width = roundDown(bounds.m_last.x() - x * m_tileSize.width());
        m_viewArea.setWidth((int)(width / m_tileSize.width()) + 1);
        float height = roundDown(bounds.m_last.y() - y * m_tileSize.height());
        m_viewArea.setHeight((int)(height / m_tileSize.height()) + 1);
        m_firstTile = CGTilePoint(x, y);
        m_gridOrigin.setX(floorModulo(x, m_gridSize));
        m_gridOrigin.setY(floorModulo(y, m_gridSize));
    }
}

void CGTexTileRenderer::createBufferTextures()
{
    CHBTrace trace(&traceCreateBufferTextures);
    trace.info(textRecreating);
    deleteBufferTextures();
    int maxSize;
    glGetIntegerv(0xd33, &maxSize);
    m_nextTile = 0;
    for (int i = 0; i < m_tiles.count(); i++) {
        resetTile(i);
        int error = glGetError();
        if (error)
            trace.error(textBeforeGenError, error);
        glGenTextures(1, &m_tiles[i].m_texture);
        error = glGetError();
        if (error)
            trace.error(textAfterGenError, error);
        openGLState.addTexture(m_tiles[i].m_texture);
        error = glGetError();
        if (error)
            trace.error(textBeforeBindError, error);
        glBindTexture(0xde1, m_tiles[i].m_texture);
        error = glGetError();
        if (error)
            trace.error(textAfterBindError, error);
        static int format = CGOpenGLConfiguration::instance().value(textInternalFormat);
        openGLState.addTextureImage(0, format, m_textureSize, m_textureSize, 0, 0x1401);
        glCopyTexImage2D(0xde1, 0, format, 0, 0, m_textureSize, m_textureSize, 0);
    }
    glGenTextures(1, &m_borderTexture);
}
