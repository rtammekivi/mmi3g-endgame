/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c memset=0x0804b7cc memcpy=0x08049910 fmodf=0x08048d40 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN14CGRenderTarget6unlockEv=0x08d0f6b0 _ZN9CGAGLBase5clearEv=0x08d0e050 _ZN16SGGlobePixelRectC1ERK18SGGlobePixelOffsetS2_=0x080bc2a0 _ZN11SGGlobeAreaC1ERKS_=0x092e4888 _ZN11SGGlobeAreaC1ERK15SGGlobePositionS2_=0x092e69c0 _ZN13CGGRTransformC1Ev=0x08d59844 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN7CHBListIiE6insertEiiPKi=0x0806dee8 _ZN7CHBListIiE6resizeEiRKi=0x0806de7c _ZN7CHBListIiEixEi=0x08073230 _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZNK7CHBListI12CScreenPointEixEi=0x08d136b0 _ZN7CHBListI14SGGlobeNewTileEC1Ev=0x092e1ef0 _ZN7CHBListI14SGGlobeNewTileED1Ev=0x092e0e98 _ZN13SGGlobeStripeC1ERK11SGGlobeAreaRK7CHBListIiE=0x092e48d0 _ZN13SGGlobeStripeD1Ev=0x092e1f10 _ZN7CHBListI13SGGlobeStripeEC1Ev=0x092e9018 _ZN7CHBListI13SGGlobeStripeED1Ev=0x092e1f28 _ZN7CHBListI13SGGlobeStripeEixEi=0x092e4900 _ZN7CHBListI13SGGlobeStripeE6insertEiiPKS0_=0x092e941c _ZN7CHBListIP8CGGRTileEC2Ev=0x0805f2ec _ZN7CHBListIP8CGGRTileED2Ev=0x0805f374 _ZN7CHBListIP8CGGRTileE6insertEiiPKS1_=0x0805f480 _ZN7CHBListIP8CGGRTileEixEi=0x0805f3e4 _ZNK7CHBListIP8CGGRTileEixEi=0x0805f3e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGlobeRenderer.h"
#include "CGAGLQnx.h"
#include "CGGRTile.h"
#include "CHBTrace.h"

struct SGStandardFile;

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" float fmodf(float value, float divisor);
extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
extern "C" void glClear(unsigned buffers) __asm__("FUN_0804c47c");
extern "C" void glFinish() __asm__("FUN_080498d8");
extern "C" void glViewport(int x, int y, int width, int height) __asm__("FUN_0804a3ac");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glCopyTexSubImage2D(unsigned target, int level, int toX, int toY, int x, int y, int width, int height) __asm__("FUN_0804aa90");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");

extern const CHBTraceInfo traceRenderStripes __asm__("d_09d89cd0");
extern const float unitSquare[8] __asm__("d_09a09798");
extern const unsigned vertexType __asm__("d_09a0a360");
extern int terrainOptions __asm__("d_09a5f64c");
extern SGStandardFile standardError __asm__("d_09a61720");
extern const char textFileError[] __asm__("s_09a09660");
extern const char textError[] __asm__("s_09a09678");
extern const char textArea[] __asm__("s_09a097b8");

enum {
    GL_LINES = 1,
    GL_TRIANGLE_STRIP = 5,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_BLEND = 0xbe2,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102,
    GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_TEXTURE = 0x1702,
    GL_NEAREST = 0x2600,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_COLOR_BUFFER_BIT = 0x4000,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

enum { HideTiles = 128, SkipCopy = 256, DrawGrid = 512 };
enum { GridSize = 8, CornerCount = 4, AllLayers = 31 };
enum { LevelStripes = 0, FastStripes = 2 };

struct SGGlobeNewTile {
    SGGlobeNewTile();
    ~SGGlobeNewTile();

    SGGlobePosition m_position;
    CScreenPoint m_cell;
};

struct SGGlobeStripe {
    SGGlobeStripe(const SGGlobeArea &area, const CHBList<int> &tiles);
    ~SGGlobeStripe();

    SGGlobeArea m_area;
    CHBList<int> m_tiles;
};

struct SGStripeSize {
    SGStripeSize(double width, double height) : m_width(width), m_height(height) {}
    SGStripeSize(const SGStripeSize &other) : m_width(other.m_width), m_height(other.m_height) {}

    double m_width;
    double m_height;
};

struct SGStripeCorner {
    SGStripeCorner() : m_x(0), m_y(0) {}
    ~SGStripeCorner() {}

    double m_x;
    double m_y;
};

struct SGStripeFactory {
    int m_0[6];
    int m_hasLevels;
    int m_28[336];
    int m_level;

    int level() const { return m_hasLevels ? m_level : 0; }
};

struct SGGridValue {
    SGGridValue() : m_value(0) {}
    ~SGGridValue() {}
    SGGridValue(float value) : m_value(value) {}
    SGGridValue &operator=(const SGGridValue &other)
    {
        m_value = other.m_value;
        return *this;
    }

    float m_value;
};

template <> CHBList<int>::CHBList();
template <> CHBList<int>::~CHBList();
template <> void CHBList<int>::insert(int index, int count, const int *values);
template <> void CHBList<int>::resize(int count, const int &value);
template <> int &CHBList<int>::operator[](int index);
template <> CScreenPoint &CHBList<CScreenPoint>::operator[](int index);
template <> const CScreenPoint &CHBList<CScreenPoint>::operator[](int index) const;
template <> CHBList<SGGlobeNewTile>::CHBList();
template <> CHBList<SGGlobeNewTile>::~CHBList();
template <> CHBList<SGGlobeStripe>::CHBList();
template <> CHBList<SGGlobeStripe>::~CHBList();
template <> SGGlobeStripe &CHBList<SGGlobeStripe>::operator[](int index);
template <> void CHBList<SGGlobeStripe>::insert(int index, int count, const SGGlobeStripe *stripes);
template <> CHBList<CGGRTile *>::CHBList();
template <> CHBList<CGGRTile *>::~CHBList();
template <> CGGRTile *&CHBList<CGGRTile *>::operator[](int index);
template <> CGGRTile *const &CHBList<CGGRTile *>::operator[](int index) const;
template <> void CHBList<CGGRTile *>::insert(int index, int count, CGGRTile *const *tiles);

class CGGRTilePointers : public CHBList<CGGRTile *> {
public:
    CGGRTilePointers() { m_default = 0; }
    void append(CGGRTile *tile) { insert(count(), 1, &tile); }
};

class CGGlobeTileDrawer {
public:
    void setTiles(const CGGRTilePointers &tiles) __asm__("FUN_092b35e0");
    void draw(const CGGRTransform &view, const SGStripeCorner *corners, SGGlobeTarget *target, float zoom, float longest, const int *cancelFlag,
        CGMapPainter *painter, int flags, int kind, int level, int width, int markedStyle, unsigned char layers, unsigned features) __asm__("FUN_092b33a4");
};

template <class T> static inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

static inline const SGGRPoint &toPoint(const SGGlobePosition &position)
{
    return reinterpret_cast<const SGGRPoint &>(position);
}

static inline SGGRPoint operator-(const SGGRPoint &a, const SGGRPoint &b)
{
    return SGGRPoint(a.x() - b.x(), a.y() - b.y());
}

static inline SGGlobeArea areaBetween(const SGGlobePosition from, const SGStripeSize size)
{
    return SGGlobeArea(from, reinterpret_cast<const SGGlobePosition &>(size));
}

static inline signed char isEmpty(const SGGlobeArea &area)
{
    return area.m_size.x() == 0 || area.m_size.y() == 0;
}

static inline const SGGlobeTransform &toTransform(const CGGRTransform &transform)
{
    return reinterpret_cast<const SGGlobeTransform &>(transform);
}

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCGGlobeRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

static inline int isFirst(int level)
{
    return level == 0;
}

static inline void setProjection(const SGGlobePoint &size)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    setOrthogonalProjection(0.0f, size.m_x / GridSize, 0.0f, size.m_y / GridSize, -1.0f, 1.0f);
    glMatrixMode(GL_MODELVIEW);
}

int CGGlobeRenderer::renderStripes(const CHBList<CGGRTile *> &tiles, const CHBList<CScreenPoint> &cells, float scale, int &changes, signed char kind, int pass, signed char &remaining)
{
    CHBTrace trace(&traceRenderStripes);
    CHBList<SGGlobeNewTile> newTiles;
    int result = 1;
    int level = 0;
    if (kind == FastStripes)
        level = m_firstLevel;
    int divisor = 1 << level;
    float factor = 1.0f / divisor;
    CHBList<SGGlobeStripe> stripes;
    SGGlobePixelRect rect(SGGlobePixelOffset(0, 0), SGGlobePixelOffset(0, 0));
    int height = m_target.m_size.m_y;
    int tilesPerStripe = height / (m_viewHeight / GridSize) * divisor;
    SGGlobePixelOffset limit(tilesPerStripe, tilesPerStripe);
    CHBList<int> group;
    for (int i = 0; i < cells.count(); i++) {
        int index = cells[i].x() + cells[i].y() * GridSize;
        SGGlobeTile &tile = m_tiles[index];
        if ((tile.isPending() && !pass && tile.m_visibility == kind && tile.isShown())
            || (pass && tile.m_visibility + tile.m_isChanged == kind && (tile.m_flags >> 2 & 1))) {
            if (tile.isInvisible())
                hbAssertFailed(3440, fileCGGlobeRenderer);
            SGGlobePixelRect cell(reinterpret_cast<const SGGlobePixelOffset &>(tile.m_40), SGGlobePixelOffset(1, 1));
            SGGlobePixelRect united = rect | cell;
            if (united.height() <= limit.y() && united.width() <= limit.x()) {
                rect = united;
            } else {
                SGGlobePosition size(m_tileWidth * rect.width(), m_tileHeight * rect.height());
                append(stripes, SGGlobeStripe(SGGlobeArea(SGGlobePosition(rect.m_position.x() * m_tileWidth + m_heightArea.x(), rect.m_position.y() * m_tileHeight + m_heightArea.y()), size), group));
                rect = cell;
                group.resize(0, 0);
            }
            append(group, index);
        }
    }
    if (rect.width() > 0 && rect.height() > 0) {
        SGGlobePosition size(m_tileWidth * rect.width(), m_tileHeight * rect.height());
        append(stripes, SGGlobeStripe(SGGlobeArea(SGGlobePosition(rect.m_position.x() * m_tileWidth + m_heightArea.x(), rect.m_position.y() * m_tileHeight + m_heightArea.y()), size), group));
    }
    SGGlobeTarget *target = &m_target;
    if (m_isCaptured)
        target = &m_capture;
    CGGlobeMutex *mutex = &target->m_mutex;
    mutex->lock();
    prepareSurface();
    m_context.graphics()->clear();
    if (kind == LevelStripes) {
        float vertices[8];
        memcpy(vertices, unitSquare, sizeof vertices);
        glVertexPointer(2, GL_FLOAT, 0, vertices);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnable(GL_TEXTURE_2D);
        float cellSize = 1.0f / GridSize;
        for (int j = 0; j < stripes.count(); j++) {
            unsigned long long now;
            hbClockTime(&now);
            if (now > m_deadline) {
                m_isTriangulated = 0;
                break;
            }
            for (int k = 0; k < stripes[j].m_tiles.count(); k++) {
                SGGlobeTile &tile = m_tiles[stripes[j].m_tiles[k]];
                if (!m_isCaptured) {
                    if (remaining <= 0) {
                        unsigned long long time;
                        hbClockTime(&time);
                        if (time > m_deadline) {
                            m_isTriangulated = 0;
                            result = 0;
                            break;
                        }
                    }
                    const CScreenPoint &cell = tile.m_40;
                    int column = wrap(cell.m_x, GridSize);
                    int row = wrap(cell.m_y, GridSize);
                    float coordinates[8];
                    memset(coordinates, 0, sizeof coordinates);
                    coordinates[0] = column * cellSize;
                    coordinates[1] = (row + 1) * cellSize;
                    coordinates[2] = column * cellSize;
                    coordinates[3] = row * cellSize;
                    coordinates[4] = (column + 1) * cellSize;
                    coordinates[5] = (row + 1) * cellSize;
                    coordinates[6] = (column + 1) * cellSize;
                    coordinates[7] = row * cellSize;
                    glMatrixMode(GL_TEXTURE);
                    glLoadIdentity();
                    glMatrixMode(GL_MODELVIEW);
                    glTexCoordPointer(2, GL_FLOAT, 0, coordinates);
                    int size = m_viewHeight / (2 * GridSize);
                    for (int step = 1; step <= m_lastLevel; step++) {
                        glBindTexture(GL_TEXTURE_2D, m_ids[step - 1]);
                        glPushMatrix();
                        glScalef(size, size, 1.0f);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                        glPopMatrix();
                        glBindTexture(GL_TEXTURE_2D, m_ids[step]);
                        glCopyTexSubImage2D(GL_TEXTURE_2D, 0, column * size, row * size, 0, 0, size, size);
                        size /= 2;
                    }
                    remaining--;
                }
                tile.m_visibility = -1;
                tile.clearFlags(SGGlobeTile::Pending);
                tile.clearFlags(SGGlobeTile::Hidden);
                tile.m_isChanged = 0;
            }
        }
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisable(GL_TEXTURE_2D);
        m_context.m_surface->deactivate();
        mutex->unlock();
        return result;
    }
    for (int j = 0; j < stripes.count(); j++) {
        if (kind != FastStripes && remaining <= 0) {
            unsigned long long now;
            hbClockTime(&now);
            if (now > m_deadline) {
                m_isTriangulated = 0;
                result = 0;
                break;
            }
        }
        CGGRTilePointers visible;
        unsigned count = tiles.count();
        for (unsigned i = 0; i < count; i++) {
            SGGlobePosition topLeft = toTransform(tiles[i]->m_transform) * SGGlobePosition(tiles[i]->m_limits.m_from.x(), tiles[i]->m_limits.m_from.y());
            SGGlobePosition bottomRight = toTransform(tiles[i]->m_transform) * SGGlobePosition(tiles[i]->m_limits.m_to.x(), tiles[i]->m_limits.m_to.y());
            SGGRPoint size = toPoint(bottomRight) - toPoint(topLeft);
            SGGlobeArea area = areaBetween(topLeft, reinterpret_cast<const SGStripeSize &>(size));
            area.intersect(stripes[j].m_area);
            if (isEmpty(area) <= 0)
                visible.append(tiles[i]);
        }
        reinterpret_cast<CGGlobeTileDrawer &>(m_surfaces).setTiles(visible);
        SGGlobeArea area(stripes[j].m_area);
        glScalef(factor, factor, 1.0f);
        CGGRTransform transform;
        transform.translate(SGGRPoint(-area.left(), -area.top()));
        transform.stretch(scale, scale);
        if (m_isCaptured) {
            SGGlobeVector corner(area.left(), area.top());
            if (stripes[j].m_tiles.count() != 1)
                hbAssertFailed(3654, fileCGGlobeRenderer);
            SGGlobeTile &tile = m_tiles[stripes[j].m_tiles[0]];
            int x = tile.m_40.m_x;
            int y = tile.m_40.m_y;
            x = wrap(x, GridSize);
            y = wrap(y, GridSize);
            x *= m_textureLength;
            y *= m_textureLength;
            const SGGlobePoint &size = m_capture.m_size;
            glViewport(x, y, size.m_x / GridSize, size.m_y / GridSize);
            setProjection(size);
        }
        if (!m_isCaptured)
            glClear(GL_COLOR_BUFFER_BIT);
        SGStripeCorner corners[CornerCount];
        invertCorners(reinterpret_cast<SGGRPoint *>(corners), transform, 0, 0, area.m_size.x() * scale, area.m_size.y() * scale);
        transform.stretch(1.0, m_heightArea.width() / m_heightArea.height());
        if ((terrainOptions & HideTiles) <= 0 && (!m_isCaptured || isFirst(level))) {
            float zoom = m_styles ? m_styles->m_camera.pose().zoom() : 0;
            reinterpret_cast<CGGlobeTileDrawer &>(m_surfaces).draw(transform, corners, target, zoom, 0, &changes, m_painter, 0, 0,
                reinterpret_cast<const SGStripeFactory *>(m_context.m_factory)->level(), 0, 0, AllLayers, 0);
        }
        glScalef(1.0f / factor, 1.0f / factor, 1.0f);
        if ((terrainOptions & DrawGrid) > 0) {
            int columns = (int)(area.m_size.x() * scale / 20.0f);
            int rows = (int)(area.m_size.y() * scale / 12.96f);
            glColor4f(0, 0, 0, 0.05f);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            int lines = columns + rows;
            SGGridValue *points = new SGGridValue[lines * 4];
            float offsetX = fmodf(area.left() * scale, 20.0f);
            float offsetY = fmodf(area.top() * scale, 12.96f);
            for (int i = 0; i < rows; i++) {
                points[i * 4] = SGGridValue(0);
                points[i * 4 + 1] = SGGridValue(i * 12.96f + offsetY);
                points[i * 4 + 2] = SGGridValue(columns * 20.0f);
                points[i * 4 + 3] = SGGridValue(i * 12.96f + offsetY);
            }
            for (int i = 0; i < columns; i++) {
                points[(rows + i) * 4] = SGGridValue(i * 20.0f + offsetX);
                points[(rows + i) * 4 + 1] = SGGridValue(0);
                points[(rows + i) * 4 + 2] = SGGridValue(i * 20.0f + offsetX);
                points[(rows + i) * 4 + 3] = SGGridValue(rows * 12.96f);
            }
            glVertexPointer(2, vertexType, 0, points);
            glDrawArrays(GL_LINES, 0, lines * 2);
            delete[] points;
            glDisable(GL_BLEND);
        }
        checkError(trace, 3843);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
        for (int k = 0; k < stripes[j].m_tiles.count(); k++) {
            SGGlobeTile &tile = m_tiles[stripes[j].m_tiles[k]];
            if ((tile.m_flags >> 1 ^ 1) & 1)
                hbAssertFailed(3853, fileCGGlobeRenderer);
            if (area.left() > tile.m_position.x() || !(area.right() > tile.m_position.x()))
                hbAssertFailed(3854, fileCGGlobeRenderer);
            if (area.top() > tile.m_position.y() || !(area.bottom() > tile.m_position.y()))
                hbAssertFailed(3855, fileCGGlobeRenderer);
            if (area.top() > tile.m_position.y() || !(area.bottom() > tile.m_position.y()))
                hbAssertFailed(3856, fileCGGlobeRenderer);
            int x = (int)((tile.m_position.x() - area.left()) / m_tileWidth + 0.5) * m_viewHeight / GridSize / divisor;
            int y = (int)((tile.m_position.y() - area.top()) / m_tileHeight + 0.5) * m_viewHeight / GridSize / divisor;
            glBindTexture(GL_TEXTURE_2D, m_ids[level]);
            checkError(trace, 3863);
            if ((terrainOptions & SkipCopy) <= 0) {
                const CScreenPoint &cell = tile.m_40;
                int toX = wrap(cell.m_x, GridSize) * m_viewHeight / GridSize / divisor;
                int toY = wrap(cell.m_y, GridSize) * m_viewHeight / GridSize / divisor;
                if (!m_isCaptured)
                    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, toX, toY, x, y, m_textureLength / divisor, m_textureLength / divisor);
                else
                    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, m_viewHeight / divisor, m_viewHeight / divisor);
            }
            remaining--;
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            if (kind != FastStripes) {
                tile.clearFlags(SGGlobeTile::Locked);
                SGGlobeArea tileArea(tile.m_position, SGGlobePosition(m_tileWidth, m_tileHeight));
                double tileSize = m_tileWidth * m_tileHeight;
                const CGGRTilePointers *list;
                double covered = 0;
                for (int i = 0; list = &visible, i < list->count(); i++) {
                    const CGGRTile *source = (*list)[i];
                    if (!source->loadState()) {
                        SGGlobeArea common(tileArea);
                        SGGlobePosition topLeft = toTransform((*list)[i]->m_transform) * SGGlobePosition((*list)[i]->m_limits.m_from.x(), (*list)[i]->m_limits.m_from.y());
                        SGGlobePosition bottomRight = toTransform((*list)[i]->m_transform) * SGGlobePosition((*list)[i]->m_limits.m_to.x(), (*list)[i]->m_limits.m_to.y());
                        SGGRPoint size = toPoint(bottomRight) - toPoint(topLeft);
                        SGGlobeArea other = areaBetween(topLeft, reinterpret_cast<const SGStripeSize &>(size));
                        common.intersect(other);
                        covered += common.m_size.x() * common.m_size.y();
                    }
                }
                if (tile.isLocked())
                    hbAssertFailed(3931, fileCGGlobeRenderer);
                if (covered * 1.0001 > tileSize)
                    tile.setFlags(SGGlobeTile::Locked);
                if (covered > tileSize)
                    fprintf(&standardError, textArea, covered, tileSize, (covered / tileSize - 1.0) * 100.0);
            }
            if (pass) {
                tile.m_isChanged--;
                if (tile.m_isChanged <= 0) {
                    if (tile.m_isChanged)
                        hbAssertFailed(3955, fileCGGlobeRenderer);
                    tile.clearFlags(SGGlobeTile::Hidden);
                }
            }
            if (tile.m_visibility == kind)
                tile.m_visibility--;
        }
    }
    if (m_context.graphics()->clientVersion() == CGAGLBase::PbufferMode || !m_context.graphics()->clientVersion())
        glFinish();
    m_context.m_surface->deactivate();
    mutex->unlock();
    return result;
}
