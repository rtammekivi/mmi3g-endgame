/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CG3dBoundsC1Ev=0x080cd118 _ZN16SGGlobePixelRectC1Ev=0x080bbd60 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN14CGRenderTarget6unlockEv=0x08d0f6b0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZNK7CHBListIiEixEi=0x080d3950 _ZN16CGGRTilePointersC2Ei=0x08072908 _ZN16CGGRTilePointersC1Ei=0x08072908 _ZN7CHBListIP8CGGRTileEC2Ev=0x0805f2ec _ZN7CHBListIP8CGGRTileEC2Ei=0x08072908 _ZN7CHBListIP8CGGRTileED2Ev=0x0805f374 _ZN7CHBListIP8CGGRTileE6insertEiiPKS1_=0x0805f480 _ZN7CHBListI11SG3DNewTileEC1Ei=0x092e3ac4 _ZN7CHBListI11SG3DNewTileED1Ev=0x092e0e98 _ZN7CHBListI11SG3DNewTileE6insertEiiPKS0_=0x092e7350 _ZN7CHBListI11SG3DNewTileE6resizeEiRKS0_=0x092e758c _ZN7CHBListI11SG3DNewTileEixEi=0x092e3b4c _ZN11SG3DNewTileC1Ev=0x092e0e20 _ZN11SG3DNewTileD1Ev=0x092e0e54 _ZN7CHBListI9SG3DPointEC2Ev=0x08d12aa8 _ZN7CHBListI9SG3DPointED2Ev=0x08d12e04 _ZN7CHBListI9SG3DPointE6insertEiiPKS0_=0x08d16108 _ZN13SG3DMeshIndexC1ERK9SG3DPointi=0x09352406 */
#include "CG3DRenderer.h"
#include "CG3dGeometry.h"
#include "CGAGLQnx.h"
#include "CGGRTile.h"
#include "CHBTrace.h"

struct SGStandardFile {
    int m_0;
};

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" float sqrtf(float value) __asm__("FUN_08049788");
extern "C" float ceilf(float value) __asm__("FUN_0804c594");
extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

extern SGStandardFile standardError __asm__("d_09a61720");
extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBTraceInfo traceCG3DRendererRender __asm__("d_09d8a13c");
extern int terrainOptions __asm__("d_09a5f67c");
extern float terrainHeightScaleA __asm__("d_09a5f674");
extern float terrainHeightScaleB __asm__("d_09a5f670");
extern const char textFileError[] __asm__("s_09a0a7ac");
extern const char textError[] __asm__("s_09a0a7c4");
extern const char textTileCount[] __asm__("s_09a0b21c");
extern const char textNoTerrain[] __asm__("s_09a0b230");
extern const char textHeightScale[] __asm__("s_09a0b248");
extern const char textNewTile[] __asm__("s_09a0b25c");
extern const char textTextureTiles[] __asm__("s_09a0b270");
extern const char textTile[] __asm__("s_09a0b280");
extern const char textAlreadyRendered[] __asm__("s_09a0b288");
extern const char textNoError[] __asm__("s_09a0b2b4");
extern const char textOpenGL[] __asm__("s_09a0b2d8");

enum {
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_TEXTURE_2D = 0xde1,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801
};
enum { FixedHeights = 4 };
enum { CornerCount = 4, HiddenTileLimit = 4 };

struct SG3DNewTile {
    SG3DNewTile();
    ~SG3DNewTile();

    SGGlobePosition m_position;
    SG3DPoint m_cell;
};

struct SG3DFlatVector {
    SG3DFlatVector() : m_x(0), m_y(0) {}
    SG3DFlatVector(float x, float y) : m_x(x), m_y(y) {}
    SG3DFlatVector(const SG3DFlatVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~SG3DFlatVector() {}
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

template <> CHBList<SG3DNewTile>::CHBList(int capacity);
template <> CHBList<SG3DNewTile>::~CHBList();
template <> SG3DNewTile &CHBList<SG3DNewTile>::operator[](int index);
template <> void CHBList<SG3DNewTile>::insert(int index, int count, const SG3DNewTile *tiles);
template <> void CHBList<SG3DNewTile>::resize(int count, const SG3DNewTile &tile);
template <> CHBList<SG3DPoint>::CHBList();
template <> CHBList<SG3DPoint>::~CHBList();
template <> void CHBList<SG3DPoint>::insert(int index, int count, const SG3DPoint *cells);
template <> CHBList<CGGRTile *>::CHBList();
template <> CHBList<CGGRTile *>::CHBList(int capacity);
template <> CHBList<CGGRTile *>::~CHBList();
template <> void CHBList<CGGRTile *>::insert(int index, int count, CGGRTile *const *tiles);
template <> const int &CHBList<int>::operator[](int index) const;

class CGGRTilePointers : public CHBList<CGGRTile *> {
public:
    CGGRTilePointers() { m_default = 0; }
    CGGRTilePointers(int capacity) : CHBList<CGGRTile *>(capacity) { m_default = 0; }
    void append(CGGRTile *tile) { insert(count(), 1, &tile); }
};

static inline SG3DFlatVector operator-(const SG3DFlatVector &a, const SG3DFlatVector &b)
{
    return SG3DFlatVector(a.x() - b.x(), a.y() - b.y());
}

static inline SG3DFlatVector operator-(const SGGlobeVector &a, const SG3DFlatVector &b)
{
    return SG3DFlatVector(a.x() - b.x(), a.y() - b.y());
}

static inline float dot(const SG3DFlatVector &a, const SG3DFlatVector &b)
{
    return a.x() * b.x() + a.y() * b.y();
}

static inline double lengthOf(const double *matrix)
{
    return sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
}

static inline SGGlobePosition toPosition(const SGGRPosition &position)
{
    return SGGlobePosition(position.m_x, position.m_y);
}

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCG3DRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

int CG3DRenderer::renderTiles(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera *const camera, int unknown, int isRedrawForced, SGGlobeStyles *styles)
{
    CHBTrace trace(&traceCG3DRendererRender);
    trace.info(textTileCount, count);
    m_viewChanges.m_flags = 0;
    m_styles = styles;
    if (!m_meshSource) {
        initializeTerrain();
        if (!m_meshSource)
            trace.warning(textNoTerrain);
    }
    if (m_styles) {
        m_heading = m_styles->m_camera.pose().heading();
        m_mapStyle = m_styles->m_mapStyle;
    }
    double scale = lengthOf(camera->viewMatrix());
    if (scale * 1.01f < m_3492 || scale * 0.99f > m_3492) {
        m_3492 = scale;
        if (styles) {
            const SGGlobeStyle &style = *styles->m_style;
            m_3956 = style.m_terrainScales[0];
            m_3960 = style.m_terrainScales[1];
        }
        if ((terrainOptions & FixedHeights) > 0) {
            m_3956 = terrainHeightScaleA;
            m_3960 = terrainHeightScaleB;
        }
        m_scale = 1.0f;
        trace.info(textHeightScale, m_scale);
        m_rectState.m_rect = SGGlobePixelRect();
    }
    int level = levelFor(reinterpret_cast<const CG3DCamera &>(*camera));
    if (level != m_level)
        m_level = level;
    int coarseness = -m_level;
    if (m_level >= 0) {
        m_tileWidth = m_heightArea.width() / (1 << m_level);
        m_tileHeight = m_heightArea.height() / (1 << m_level);
    } else {
        m_tileWidth = m_heightArea.width() * (1 << coarseness);
        m_tileHeight = m_heightArea.height() * (1 << coarseness);
    }
    double stripeScale = m_stripeSize.x() / m_tileWidth;
    if (isRedrawForced) {
        for (int i = 0; i < m_grid.count(); i++) {
            SG3DTile &tile = m_tiles[i];
            tile.m_flags &= ~SG3DTile::Locked;
            tile.m_flags |= SG3DTile::Visible | SG3DTile::Hidden;
        }
    }
    {
    CGGRTilePointers changedTiles(count);
    for (unsigned i = 0; i < count; i++) {
        if (tiles && tiles[i]) {
            changedTiles.append(tiles[i]);
            int isLocked = 0;
            if (tiles[i]->loadState() == 2 || tiles[i]->loadState() == 3 || tiles[i]->isFixed())
                isLocked = 1;
            if (!tiles[i]->m_68) {
                trace.info(textNewTile, i, tiles[i]);
                const CGGRTile &tile = *tiles[i];
                const SGGlobeTransform &transform = reinterpret_cast<const SGGlobeTransform &>(tile.m_transform);
                SGGlobePosition topLeft = transform * toPosition(tile.m_limits.m_from);
                SGGlobePosition bottomRight = transform * toPosition(tile.m_limits.m_to);
                setVisible(topLeft, bottomRight, isLocked);
            }
        }
    }
    int hiddenCount = 0;
    for (int i = 0; i < m_grid.count(); i++)
        hiddenCount += m_tiles[i].isHidden();
    if (hiddenCount > HiddenTileLimit) {
        trace.info(textTextureTiles, m_grid.count());
        for (int i = 0; i < m_grid.count(); i++) {
            SG3DTile &tile = m_tiles[i];
            if (tile.isHidden()) {
                tile.m_textureState = 0;
                tile.m_flags &= ~SG3DTile::Hidden;
                trace.info(textTile, i);
                if (tile.isUnchecked())
                    hbAssertFailed(1339, fileCG3DRenderer);
            }
        }
    }
    CG3dBounds bounds;
    {
        float surfaceWidth = m_context.m_device->m_size.m_x;
        int margin = m_textureArea.width() - m_nearWidth;
        int left = (int)(margin * camera->offset().x() / surfaceWidth);
        int right = (int)(margin * (camera->offset().x() / surfaceWidth - 1.0));
        SGGlobeTransform inverse = reinterpret_cast<const SGGlobeTransform *>(camera->viewMatrix())->inverse();
        SGGlobeVector corners[CornerCount] = {
            SGGlobeVector(m_textureArea.m_position.x(), m_textureArea.m_position.y()),
            SGGlobeVector(m_textureArea.m_position.x() + m_textureArea.width(), m_textureArea.m_position.y()),
            SGGlobeVector(m_textureArea.m_position.x() + m_textureArea.width() + right, m_textureArea.m_position.y() + m_textureArea.height()),
            SGGlobeVector(m_textureArea.m_position.x() + left, m_textureArea.m_position.y() + m_textureArea.height())
        };
        SG3DFlatVector points[CornerCount];
        int i;
        for (i = 0; i < CornerCount; i++) {
            corners[i] = inverse * corners[i];
            points[i].m_x = corners[i].x();
            points[i].m_y = corners[i].y();
            bounds.extend(reinterpret_cast<const CG3dPoint2 &>(corners[i]));
        }
        SGGlobeVector topLeft(bounds.left(), bounds.top());
        SGGlobeVector bottomRight(bounds.right(), bounds.bottom());
        SG3DCell first = cellAt(topLeft, m_level);
        SG3DCell last = cellAt(bottomRight, m_level);
        int columns = last.x() - first.x() + 1;
        int rows = last.y() - first.y() + 1;
        SG3DFlatVector normals[CornerCount];
        for (i = 0; i < CornerCount; i++) {
            SG3DFlatVector side = points[(i + 1) % CornerCount] - points[i];
            float factor = 1.0f / ceilf(sqrtf(side.x() * side.x() + side.y() * side.y()));
            normals[i].m_x = side.y() * factor;
            normals[i].m_y = -side.x() * factor;
        }
        float radius = ceilf(m_tileHeight * sqrtf(2.0f) * 0.5);
        m_redrawDelay = 0;
        int index;
        for (index = 0; index < m_grid.count(); index++)
            m_tiles[index].m_flags &= ~SG3DTile::Loaded;
        CHBList<SG3DNewTile> newTiles(0);
        SG3DNewTile newTile;
        for (int row = 0; row < rows; row++) {
            for (int column = 0; column < columns; column++) {
                SGGlobePosition position((first.m_x + column) * m_tileWidth + m_heightArea.x(), (first.m_y + row) * m_tileHeight + m_heightArea.y());
                SG3DPoint cell(first.m_x + column, first.m_y + row);
                SGGlobeVector center(position.x() + m_tileWidth * 0.5, position.y() + m_tileHeight * 0.5);
                int isOutside = 0;
                for (int i = 0; i < CornerCount; i++) {
                    SG3DFlatVector offset = center - points[i];
                    if (dot(offset, normals[i]) < -radius) {
                        isOutside = 1;
                        break;
                    }
                }
                for (index = 0; index < m_grid.count(); index++) {
                    SG3DTile &tile = m_tiles[index];
                    if (tile.m_cell == cell && tile.m_level == m_level) {
                        if (!isOutside)
                            tile.m_flags |= SG3DTile::Loaded;
                        isOutside = 1;
                        break;
                    }
                }
                if (!isOutside) {
                    newTile.m_position = position;
                    newTile.m_cell = SG3DPoint(first.m_x + column, first.m_y + row);
                    newTiles.insert(newTiles.count(), 1, &newTile);
                }
            }
        }
        for (int i = 0; i < newTiles.count(); i++) {
            SG3DTile &tile = m_tiles[wrap(newTiles[i].m_cell.m_x, m_grid.columns()) + wrap(newTiles[i].m_cell.m_y, m_grid.rows()) * m_grid.columns()];
            if (tile.m_cell == newTiles[i].m_cell && tile.m_level == m_level)
                trace.warning(textAlreadyRendered);
            if (tile.isUnloaded()) {
                tile.m_32 = -1;
                tile.m_flags = 0;
                tile.m_state = 0;
                tile.m_position = newTiles[i].m_position;
                tile.m_cell = newTiles[i].m_cell;
                tile.m_level = m_level;
                tile.m_textureState = 0;
                tile.m_flags |= SG3DTile::Loaded | SG3DTile::Visible | SG3DTile::Changed;
                tile.m_flags &= ~SG3DTile::Hidden;
            }
        }
        SGGlobeVector center(camera->pose().center().x(), camera->pose().center().y());
        if (m_meshSource) {
            int meshLevel = m_level - 2;
            if (meshLevel < 0)
                meshLevel = 0;
            SG3DCell cell = cellAt(center, meshLevel);
            SG3DMeshIndex meshIndex(cell, meshLevel);
            SGGlobeVector coordinate = toTile(center, reinterpret_cast<const SG3DTilePosition &>(meshIndex));
            float error = m_meshSource->error(coordinate, meshIndex);
            if (error != -1.0f) {
                if (styles) {
                    float distance = 40000.0f / (200.0f + error) + error;
                    float meshScale = styles->m_style->m_meshScale;
                    m_heightFactor = m_heightArea.height() / (meshScale * distance * (1 << meshLevel));
                    if (m_heightFactor < 1.0f)
                        m_heightFactor = 1.0f;
                }
            } else {
                trace.info(textNoError);
            }
        }
        triangulateTerrain(*camera);
        newTiles.resize(0, SG3DNewTile());
        CG3DCellList cells;
        for (index = 0; index < m_grid.count(); index++) {
            SG3DTile &tile = m_tiles[index];
            if (tile.isLoaded() && tile.isVisible()) {
                const SG3DPoint &position = tile.m_cell;
                SG3DPoint cell(wrap(position.m_x, m_grid.m_columns), wrap(position.m_y, m_grid.m_rows));
                if (cells.find(cell) == -1)
                    cells.insert(cells.count(), 1, &cell);
            }
        }
        if (m_hasLevels)
            unlockTiles(reinterpret_cast<const CG3DCamera *>(camera), m_3492);
        m_4432 = 0;
        if (cells.count()) {
            CGGRTilePointers visibleTiles;
            if (tiles) {
                for (unsigned i = 0; i < count; i++) {
                    CGGRTile *tile = tiles[i];
                    if (tile)
                        visibleTiles.append(tile);
                }
            }
            CGMemTrackerScope scope((CHBString(textOpenGL)));
            m_context.surface()->m_target.lock();
            m_context.graphics()->makeCurrent(m_context.surface());
            const int &configuration = (*m_configurations)[0];
            m_context.m_surface->setConfiguration(configuration);
            m_store.restore();
            m_context.m_surface->resetConfiguration();
            checkError(trace, 1655);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            m_context.surface()->m_target.unlock();
            if (m_buffered) {
                m_context.surface()->m_target.lock();
                m_context.graphics()->makeCurrent(m_context.surface());
                m_context.m_surface->unbind(m_target);
                glBindTexture(GL_TEXTURE_2D, 0);
                m_context.surface()->m_target.unlock();
            }
            signed char remaining = 1;
            int isUnfinished = 1;
            if (!m_buffered) {
                isUnfinished = renderStripes(visibleTiles, cells, stripeScale, m_viewChanges, 2, 0, remaining);
                if (isUnfinished || remaining > 0)
                    isUnfinished = renderStripes(visibleTiles, cells, stripeScale, m_viewChanges, 2, 1, remaining);
                m_4432 = isUnfinished ^ 1;
            }
            if (isUnfinished || remaining > 0)
                isUnfinished = renderStripes(visibleTiles, cells, stripeScale, m_viewChanges, 3, 0, remaining);
            if (isUnfinished || remaining > 0)
                renderStripes(visibleTiles, cells, stripeScale, m_viewChanges, 3, 1, remaining);
            if (m_buffered) {
                m_context.surface()->m_target.lock();
                m_context.graphics()->makeCurrent(m_context.surface());
                glBindTexture(GL_TEXTURE_2D, m_4420);
                m_context.m_surface->bind(m_target);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                m_context.surface()->m_target.unlock();
            }
        }
    }
    m_projection = (CG3DCamera *)camera;
    render(reinterpret_cast<const SGGlobeHeightArea &>(bounds), count, tiles, camera, styles ? styles->m_mode : 0);
    m_3796 = 0;
    }
    return 1;
}
