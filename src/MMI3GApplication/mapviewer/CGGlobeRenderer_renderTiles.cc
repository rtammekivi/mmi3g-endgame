/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17SGGlobeHeightAreaC1ERK13SGGlobeVectorRK13SGGlobeExtent=0x092e54c8 _ZN16SGGlobePixelRectC1Ev=0x080bbd60 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN14CGRenderTarget6unlockEv=0x08d0f6b0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN15CGGlobeTileListC1Ei=0x092e3a94 _ZN15CGGlobeTileListD1Ev=0x08d33c3c _ZN13SGGlobeBoundsC1Ev=0x080cd118 _ZN13SGGlobeBoundsC1Effff=0x092e0e02 _ZN16CGGRTilePointersC1Ev=0x0805f2ec _ZN7CHBListIP8CGGRTileEC2Ev=0x0805f2ec _ZN7CHBListIP8CGGRTileED2Ev=0x0805f374 _ZN7CHBListIP8CGGRTileE6insertEiiPKS1_=0x0805f480 _ZN16CGGlobeTileOrderC1Ei=0x092e7244 _ZN16CGGlobeTileOrderD1Ev=0x092e725c _ZN14SGGlobeNewTileC1Ev=0x092e0e20 _ZN14SGGlobeNewTileD1Ev=0x092e0e54 _ZN14SGGlobeTileKeyC1ERKfRK14SGGlobeNewTile=0x092e5964 _ZN14SGGlobeTileKeyD1Ev=0x092e3b34 _ZN7CHBListI14SGGlobeNewTileEC1Ei=0x092e3ac4 _ZN7CHBListI14SGGlobeNewTileED1Ev=0x092e0e98 _ZN7CHBListI14SGGlobeNewTileE6insertEiiPKS0_=0x092e7350 _ZN7CHBListI14SGGlobeNewTileE6resizeEiRKS0_=0x092e758c _ZN7CHBListI14SGGlobeNewTileEixEi=0x092e3b4c _ZN7CHBListI12CScreenPointEC1Ev=0x08d12aa8 _ZN7CHBListI12CScreenPointED1Ev=0x08d12e04 _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEC1Ei=0x092e3b84 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEC1Ei=0x092e3be0 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsEC1Ei=0x08d13284 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsED1Ev=0x08d132a8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6insertEiiPKS2_=0x08d15b00 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6insertEiiPKS2_=0x08d1585c _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEED1Ev=0x08d12eec _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEED1Ev=0x08d12ff8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#define CGSCENERY_FILE "s_09a094c0"
#include "CGGlobeRenderer.h"
#include "CGAGLQnx.h"
#include "CGGRTile.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" float sqrtf(float value) __asm__("FUN_08049788");
extern "C" float ceilf(float value) __asm__("FUN_0804c594");
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBTraceInfo traceRenderTiles __asm__("d_09d89cc4");
extern int terrainOptions __asm__("d_09a5f64c");
extern float terrainHeightScaleA __asm__("d_09a5f648");
extern float terrainHeightScaleB __asm__("d_09a5f644");
extern const char textTileCount[] __asm__("s_09a097e4");
extern const char textHeightScale[] __asm__("s_09a097f8");
extern const char textNewTile[] __asm__("s_09a0980c");
extern const char textLine[] __asm__("s_09a09820");
extern const char textPath[] __asm__("s_09a09834");
extern const char textAlreadyRendered[] __asm__("s_09a09888");
extern const char textOpenGL[] __asm__("s_09a098b4");

enum { FixedHeights = 4 };
enum { CornerCount = 4, GridSize = 8, WorldLevel = 3 };

typedef CGSceneryContainerPointer<CGSceneryContainer> CGSceneryContainerRef;
typedef CGSceneryContainerPointer<CGSceneryImageContainer> CGSceneryImageContainerRef;

class SGGlobeBounds {
public:
    SGGlobeBounds();
    SGGlobeBounds(float left, float top, float right, float bottom);
    void extend(const SGGlobeVector &point) __asm__("FUN_080cd5ec");
    float left() const { return m_minimum.x(); }
    float top() const { return m_minimum.y(); }
    float right() const { return m_maximum.x(); }
    float bottom() const { return m_maximum.y(); }

private:
    SGGlobeVector m_minimum;
    SGGlobeVector m_maximum;
};

struct SGGlobeNewTile {
    SGGlobeNewTile();
    ~SGGlobeNewTile();

    SGGlobePosition m_position;
    CScreenPoint m_cell;
};

struct SGGlobeTileKey {
    SGGlobeTileKey(const float &distance, const SGGlobeNewTile &tile);
    ~SGGlobeTileKey();

    float m_distance;
    SGGlobeNewTile m_tile;
};

class CGGlobeTileOrder {
public:
    CGGlobeTileOrder(int capacity);
    ~CGGlobeTileOrder();
    int count() const { return m_count; }
    const SGGlobeTileKey &operator[](int index) const __asm__("FUN_092e58fc");
    bool insert(const SGGlobeTileKey &key) __asm__("FUN_092e92c0");
    void remove(int first, int last) __asm__("FUN_092e9060");
    void removeLast() { int last = count() - 1; remove(last, last); }

private:
    int m_count;
    int m_4[11];
};

struct SGGlobeFlatVector {
    SGGlobeFlatVector() : m_x(0), m_y(0) {}
    SGGlobeFlatVector(float x, float y) : m_x(x), m_y(y) {}
    SGGlobeFlatVector(const SGGlobeFlatVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~SGGlobeFlatVector() {}
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

template <> CHBList<SGGlobeNewTile>::CHBList(int capacity);
template <> CHBList<SGGlobeNewTile>::~CHBList();
template <> SGGlobeNewTile &CHBList<SGGlobeNewTile>::operator[](int index);
template <> void CHBList<SGGlobeNewTile>::insert(int index, int count, const SGGlobeNewTile *tiles);
template <> void CHBList<SGGlobeNewTile>::resize(int count, const SGGlobeNewTile &tile);
template <> CHBList<CScreenPoint>::CHBList();
template <> CHBList<CScreenPoint>::~CHBList();
template <> void CHBList<CScreenPoint>::insert(int index, int count, const CScreenPoint *cells);
template <> CHBList<CGGRTile *>::CHBList();
template <> CHBList<CGGRTile *>::~CHBList();
template <> void CHBList<CGGRTile *>::insert(int index, int count, CGGRTile *const *tiles);
template <> CHBList<CGSceneryContainerRef>::CHBList(int capacity);
template <> CHBList<CGSceneryContainerRef>::~CHBList();
template <> void CHBList<CGSceneryContainerRef>::insert(int index, int count, const CGSceneryContainerRef *values);
template <> CHBList<CGSceneryImageContainerRef>::CHBList(int capacity);
template <> CHBList<CGSceneryImageContainerRef>::~CHBList();
template <> void CHBList<CGSceneryImageContainerRef>::insert(int index, int count, const CGSceneryImageContainerRef *values);
template <> CGSceneryTileIds::CHBSortedList(int allowsDuplicates);
template <> CGSceneryTileIds::~CHBSortedList();

class CGGRTilePointers : public CHBList<CGGRTile *> {
public:
    CGGRTilePointers() { m_default = 0; }
    void append(CGGRTile *tile) { insert(count(), 1, &tile); }
};

template <class T> static inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

static inline SGGlobeFlatVector operator-(const SGGlobeFlatVector &a, const SGGlobeFlatVector &b)
{
    return SGGlobeFlatVector(a.x() - b.x(), a.y() - b.y());
}

static inline SGGlobeFlatVector operator-(const SGGlobeVector &a, const SGGlobeFlatVector &b)
{
    return SGGlobeFlatVector(a.x() - b.x(), a.y() - b.y());
}

static inline float dot(const SGGlobeFlatVector &a, const SGGlobeFlatVector &b)
{
    return a.x() * b.x() + a.y() * b.y();
}

static inline int operator==(const SGGlobePosition &a, const SGGlobePosition &b)
{
    return a.m_x == b.m_x && a.m_y == b.m_y;
}

static inline int operator==(const CScreenPoint &a, const CScreenPoint &b)
{
    return a.m_x == b.m_x && a.m_y == b.m_y;
}

static inline double lengthOf(const double *matrix)
{
    return sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
}

static inline SGGlobePosition toPosition(const SGGRPosition &position)
{
    return SGGlobePosition(position.m_x, position.m_y);
}

int CGGlobeRenderer::renderTiles(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera *const camera, int unknown, int isRedrawForced, SGGlobeStyles *styles)
{
    CHBTrace trace(&traceRenderTiles);
    trace.info(textTileCount, count);
    m_isTriangulated = 1;
    m_styles = styles;
    m_heightArea = SGGlobeHeightArea(SGGlobeVector(-0.0f, -0.0f), SGGlobeExtent(25920000.0f, 20000000.0f));
    if (m_styles) {
        m_heading = m_styles->m_camera.pose().heading();
        m_mapStyle = m_styles->m_mapStyle;
    }
    double scale = lengthOf(camera->viewMatrix());
    if (scale * 1.01f < m_7240 || scale * 0.99f > m_7240) {
        m_7240 = scale;
        if (styles) {
            const SGGlobeStyle &style = *styles->m_style;
            m_7748 = style.m_terrainScales[0];
            m_7752 = style.m_terrainScales[1];
        }
        if ((terrainOptions & FixedHeights) > 0) {
            m_7748 = terrainHeightScaleA;
            m_7752 = terrainHeightScaleB;
        }
        m_heightScale = 1.0f;
        trace.info(textHeightScale, m_heightScale);
        m_7640 = 0;
        m_rectState.m_rect = SGGlobePixelRect();
    }
    double textureScale = m_textureLength / m_7240;
    float zoom = camera->pose().zoom();
    if (styles) {
        unsigned largest = styles->m_style->m_largestScale;
        unsigned smallest = styles->m_style->m_smallestScale;
        m_7656 = zoom < largest ? zoom > smallest ? (zoom - smallest) / (largest - smallest) : 0.0f : 1.0f;
    }
    m_level = levelFor(textureScale);
    int coarseness = -m_level;
    if (m_level >= 0) {
        m_tileWidth = m_heightArea.width() / (1 << m_level);
        m_tileHeight = m_heightArea.height() / (1 << m_level);
    } else {
        m_tileWidth = m_heightArea.width() * (1 << coarseness);
        m_tileHeight = m_heightArea.height() * (1 << coarseness);
    }
    double stripeScale = textureScale * scale / m_tileWidth;
    CGGlobeTileList changedTiles(count);
    for (unsigned i = 0; i < count; i++) {
        if (tiles && tiles[i]) {
            changedTiles.append(tiles[i]);
            int isLocked = 0;
            if (tiles[i]->loadState() == 2 || tiles[i]->loadState() == 3)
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
    SGGlobeBounds bounds;
    SGGlobeBounds visible;
    {
        float surfaceWidth = m_context.m_device->m_size.m_x;
        const CScreenRect &area = m_visibleRect;
        const CScreenSize &size = area.m_size;
        int margin = area.m_size.m_width - m_3380;
        int left = (int)(margin * camera->offset().x() / surfaceWidth);
        int right = (int)(margin * (camera->offset().x() / surfaceWidth - 1.0));
        SGGlobeTransform inverse = reinterpret_cast<const SGGlobeTransform *>(camera->viewMatrix())->inverse();
        SGGlobeVector corners[CornerCount] = {
            SGGlobeVector(area.x(), area.y()),
            SGGlobeVector(area.x() + area.m_size.m_width, area.y()),
            SGGlobeVector(area.x() + area.m_size.m_width + right, area.y() + size.m_height),
            SGGlobeVector(area.x() + left, area.y() + size.m_height)
        };
        SGGlobeFlatVector points[CornerCount];
        int i;
        for (i = 0; i < CornerCount; i++) {
            corners[i] = inverse * corners[i];
            points[i].m_x = corners[i].x();
            points[i].m_y = corners[i].y();
            visible.extend(corners[i]);
        }
        if (visible.bottom() > 10000000.0f)
            visible = SGGlobeBounds(-12960000.0f, visible.top(), 12960000.0f, 10000000.0f);
        if (visible.bottom() < -10000000.0f)
            visible = SGGlobeBounds(-12960000.0f, -10000000.0f, 12960000.0f, visible.bottom());
        SGGlobeVector topLeft(visible.left(), visible.top());
        SGGlobeVector bottomRight(visible.right(), visible.bottom());
        int firstX, firstY, lastX, lastY;
        cellAt(firstX, firstY, topLeft, m_level);
        cellAt(lastX, lastY, bottomRight, m_level);
        if (m_level == WorldLevel) {
            firstX = -GridSize / 2;
            firstY = -GridSize / 2;
            lastX = GridSize / 2 - 1;
            lastY = GridSize / 2 - 1;
        }
        int columns = lastX - firstX + 1;
        int rows = lastY - firstY + 1;
        bounds = visible;
        SGGlobeFlatVector normals[CornerCount];
        for (i = 0; i < CornerCount; i++) {
            SGGlobeFlatVector side = points[(i + 1) % CornerCount] - points[i];
            float factor = 1.0f / ceilf(sqrtf(side.x() * side.x() + side.y() * side.y()));
            normals[i].m_x = side.y() * factor;
            normals[i].m_y = -side.x() * factor;
        }
        float radius = ceilf(m_tileHeight * sqrtf(2.0f) * 0.5);
        double tileHeight;
        if (m_level >= 0)
            tileHeight = (double)m_heightArea.height() / (1 << m_level);
        else
            tileHeight = m_heightArea.height() * (1 << coarseness);
        trace.info(textLine, textPath, 1192);
        CGGlobeTileOrder order(TileCount);
        m_redrawDelay = 0;
        int index;
        for (index = 0; index < TileCount; index++)
            m_tiles[index].clearFlags(SGGlobeTile::Visible);
        SGGlobeNewTile newTile;
        for (int row = 0; row < rows; row++) {
            for (int column = 0; column < columns; column++) {
                if (tileHeight != m_tileHeight)
                    hbAssertFailed(1217, fileCGGlobeRenderer);
                SGGlobePosition position((firstX + column) * m_tileWidth + m_heightArea.x(), (firstY + row) * m_tileHeight + m_heightArea.y());
                int isOutside = 0;
                float distance = 0;
                SGGlobeVector center(position.x() + m_tileWidth * 0.5, position.y() + m_tileHeight * 0.5);
                for (int i = 0; i < CornerCount; i++) {
                    SGGlobeFlatVector offset = center - points[i];
                    float length = dot(offset, normals[i]);
                    if (length < -radius) {
                        isOutside = 1;
                        break;
                    }
                    if (i == 2)
                        distance = length;
                }
                for (index = 0; index < TileCount; index++) {
                    SGGlobeTile &tile = m_tiles[index];
                    if (tile.m_position == position && tile.m_level == m_level && tile.m_16 == m_7656) {
                        if (!isOutside)
                            tile.setFlags(SGGlobeTile::Visible);
                        isOutside = 1;
                        break;
                    }
                }
                if (!isOutside) {
                    if (order.count() == TileCount && order[TileCount - 1].m_distance > distance) {
                        order.removeLast();
                        m_redrawDelay = 10;
                    }
                    if (order.count() < TileCount) {
                        newTile.m_position = position;
                        newTile.m_cell = CScreenPoint(firstX + column, firstY + row);
                        order.insert(SGGlobeTileKey(distance, newTile));
                    } else
                        m_redrawDelay = 10;
                }
            }
        }
        CHBList<SGGlobeNewTile> newTiles(order.count());
        int orderCount = order.count();
        for (int i = 0; i < orderCount; i++)
            append(newTiles, order[i].m_tile);
        if (newTiles.count() != order.count())
            m_redrawDelay = 10;
        for (int i = 0; i < newTiles.count(); i++) {
            SGGlobeTile &tile = m_tiles[wrap(newTiles[i].m_cell.m_x, GridSize) + wrap(newTiles[i].m_cell.m_y, GridSize) * GridSize];
            if (tile.m_40 == newTiles[i].m_cell && tile.m_level == m_level && tile.m_16 == m_7656)
                trace.warning(textAlreadyRendered);
            if (tile.isInvisible()) {
                if (tile.m_position == newTiles[i].m_position && tile.m_level == m_level && tile.m_16 == m_7656) {
                    hbAssertFailed(1338, fileCGGlobeRenderer);
                    if (tile.isShown())
                        hbAssertFailed(1339, fileCGGlobeRenderer);
                    if (!(tile.m_40 == newTiles[i].m_cell))
                        hbAssertFailed(1340, fileCGGlobeRenderer);
                    tile.setFlags(SGGlobeTile::Visible | SGGlobeTile::Pending);
                    tile.clearFlags(SGGlobeTile::Locked);
                } else {
                    tile.m_flags = 0;
                    tile.m_state = 2;
                    tile.m_position = newTiles[i].m_position;
                    tile.m_40 = newTiles[i].m_cell;
                    tile.m_level = m_level;
                    tile.setFlags(SGGlobeTile::Visible | SGGlobeTile::Pending | SGGlobeTile::NeedsUpload);
                }
                tile.m_16 = m_7656;
                tile.m_visibility = 2;
                tile.clearFlags(SGGlobeTile::Hidden);
                tile.m_isChanged = 0;
            }
        }
        SGGlobeVector center(camera->pose().center().x(), camera->pose().center().y());
        int centerX, centerY;
        cellAt(centerX, centerY, center, m_level);
        centerX = wrap(centerX, GridSize);
        centerY = wrap(centerY, GridSize);
        newTiles.resize(0, SGGlobeNewTile());
        CHBList<CScreenPoint> cells;
        int x = 0;
        int y = 0;
        int stepX = 0;
        int stepY = 1;
        int remainingSteps = 1;
        int length = 1;
        CScreenPoint cell(centerX, centerY);
        for (index = 0; index < TileCount; index++) {
            cell.m_x = wrap(centerX + x, GridSize);
            cell.m_y = wrap(centerY + y, GridSize);
            const SGGlobeTile &tile = m_tiles[cell.m_x + cell.m_y * GridSize];
            if (tile.isVisible() && (tile.isPending() || tile.needsUpload()))
                append(cells, cell);
            stepSpiral(x, y, stepX, stepY, remainingSteps, length);
        }
        if (m_hasLevels)
            updateTextureLevels(*camera, m_7240);
        if (cells.count()) {
            CGGRTilePointers visibleTiles;
            if (tiles) {
                for (unsigned i = 0; i < count; i++) {
                    CGGRTile *tile = tiles[i];
                    if (tile)
                        visibleTiles.append(tile);
                }
            }
            unsigned long long budget = 0;
            CGMemTrackerScope scope((CHBString(textOpenGL)));
            m_context.surface()->m_target.lock();
            m_context.graphics()->makeCurrent(m_context.surface());
            m_store.restore();
            m_context.surface()->m_target.unlock();
            int changes = 0;
            unsigned long long start;
            hbClockTime(&start);
            unsigned long long elapsed = start - (m_deadline - m_7932);
            budget = m_7932;
            if (m_7932 / 2 > elapsed)
                budget -= elapsed;
            else if (budget > elapsed)
                budget = elapsed;
            else
                budget = m_7932;
            signed char remaining = 1;
            renderStripes(visibleTiles, cells, stripeScale, changes, 2, 0, remaining);
            renderStripes(visibleTiles, cells, stripeScale, changes, 2, 1, remaining);
            if (!m_isTriangulated)
                hbAssertFailed(1447, fileCGGlobeRenderer);
            remaining = 1;
            m_deadline = start + budget / 2;
            int isUnfinished = renderStripes(visibleTiles, cells, stripeScale, changes, 1, 0, remaining);
            if (isUnfinished || remaining > 0)
                isUnfinished = renderStripes(visibleTiles, cells, stripeScale, changes, 1, 1, remaining);
            m_isQuickDraw = isUnfinished ^ 1;
            if (isUnfinished || remaining > 0)
                isUnfinished = renderStripes(visibleTiles, cells, stripeScale, changes, 0, 0, remaining);
            if (isUnfinished || remaining > 0)
                renderStripes(visibleTiles, cells, stripeScale, changes, 0, 1, remaining);
            m_deadline = start + budget;
        }
    }
    m_projection = (CGGlobeCamera *)camera;
    setView(reinterpret_cast<const SGGlobeHeightArea &>(visible), count, tiles, *camera, styles ? styles->m_mode : 0);
    if (m_models && m_styles && m_styles->m_scenery) {
        CGSceneryData *scenery = m_styles->m_scenery;
        CHBList<CGSceneryContainerRef> containers(1);
        CHBList<CGSceneryImageContainerRef> images(1);
        CGSceneryTileIds tileIds;
        CGSceneryTileIds imageTileIds;
        if (scenery->hasNewContainers())
            append(containers, scenery->takeContainer());
        if (scenery->hasNewImages())
            append(images, scenery->takeImage());
        scenery->collectTileIds(&tileIds, &imageTileIds);
        m_context.surface()->m_target.lock();
        m_context.graphics()->makeCurrent(m_context.surface());
        m_models->update(containers, images, tileIds, imageTileIds);
        m_context.surface()->m_target.unlock();
    }
    m_7544 = 0;
    return 1;
}

SGGlobeBounds::SGGlobeBounds(float left, float top, float right, float bottom) : m_minimum(left, top), m_maximum(right, bottom)
{
}
