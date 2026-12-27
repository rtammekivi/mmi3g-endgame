/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c memset=0x0804b7cc memcpy=0x08049910 fmodf=0x08048d40 ceil=0x080494b0 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN14CGRenderTarget6unlockEv=0x08d0f6b0 _ZN9CGAGLBase5clearEv=0x08d0e050 _ZN16SGGlobePixelRectC1ERK18SGGlobePixelOffsetS2_=0x080bc2a0 _ZN16SGGlobePixelRectC1ERKS_=0x08121ba0 _ZN11SGGlobeAreaC1ERKS_=0x092e4888 _ZN11SGGlobeAreaC1ERK15SGGlobePositionS2_=0x092e69c0 _ZN13CGGRTransformC1Ev=0x08d59844 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN7CHBListIiE6insertEiiPKi=0x0806dee8 _ZN7CHBListIiE6resizeEiRKi=0x0806de7c _ZN7CHBListIiEixEi=0x08073230 _ZNK7CHBListIiEixEi=0x080a0610 _ZNK7CHBListI9SG3DPointEixEi=0x08d136b0 _ZN7CHBListI11SG3DNewTileEC1Ev=0x092e1ef0 _ZN7CHBListI11SG3DNewTileED1Ev=0x092e0e98 _ZN10SG3DStripeC1ERK16SGGlobePixelRectRK7CHBListIiE=0x092f72ec _ZN10SG3DStripeD1Ev=0x092f6584 _ZN7CHBListI10SG3DStripeEC1Ev=0x092fa958 _ZN7CHBListI10SG3DStripeED1Ev=0x092f659c _ZN7CHBListI10SG3DStripeEixEi=0x092fa9b4 _ZN7CHBListI10SG3DStripeE6insertEiiPKS0_=0x093015b8 _ZN14SG3DTextureKeyC1ERK9SG3DPointRK7CHBListIiE=0x092fa978 _ZN14SG3DTextureKeyD1Ev=0x092fa99c _ZN16CG3DTexturePartsC1Ev=0x093013fc _ZN16CG3DTexturePartsD1Ev=0x092ff238 _ZN7CHBListIP8CGGRTileEC2Ev=0x0805f2ec _ZN7CHBListIP8CGGRTileED2Ev=0x0805f374 _ZN7CHBListIP8CGGRTileE6insertEiiPKS1_=0x0805f480 _ZN7CHBListIP8CGGRTileEixEi=0x0805f3e4 _ZNK7CHBListIP8CGGRTileEixEi=0x0805f3e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CG3DRenderer.h"
#include "CGAGLQnx.h"
#include "CGGRTile.h"
#include "CHBTrace.h"

struct SGStandardFile;

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" float fmodf(float value, float divisor);
extern "C" double ceil(double value);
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
extern "C" void glClear(unsigned buffers) __asm__("FUN_0804c47c");
extern "C" void glFinish() __asm__("FUN_080498d8");
extern "C" void glViewport(int x, int y, int width, int height) __asm__("FUN_0804a3ac");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glCopyTexSubImage2D(unsigned target, int level, int toX, int toY, int x, int y, int width, int height) __asm__("FUN_0804aa90");
extern "C" void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");

extern const CHBTraceInfo traceRenderStripes __asm__("d_09d8a148");
extern const float unitSquare[8] __asm__("d_09a0af44");
extern const unsigned vertexType __asm__("d_09a0a360");
extern int terrainOptions __asm__("d_09a5f67c");
extern SGStandardFile standardError __asm__("d_09a61720");
extern const char textFileError[] __asm__("s_09a0a7ac");
extern const char textError[] __asm__("s_09a0a7c4");
extern const char textTilesPerTexture[] __asm__("s_09a0af64");
extern const char textTextureStripes[] __asm__("s_09a0af84");
extern const char textTextureSize[] __asm__("s_09a0afc8");
extern const char textCopyFrom[] __asm__("s_09a0aff8");
extern const char textCopyTo[] __asm__("s_09a0b020");
extern const char textCopy[] __asm__("s_09a0b048");
extern const char textRects[] __asm__("s_09a0b068");
extern const char textArea[] __asm__("s_09a0b0b0");
extern const char textDivisor[] __asm__("s_09a0b0dc");
extern const char textStripe[] __asm__("s_09a0b0f8");
extern const char textOffset[] __asm__("s_09a0b120");
extern const char textTileSize[] __asm__("s_09a0b138");
extern const char textSize[] __asm__("s_09a0b15c");

enum {
    GL_LINES = 1,
    GL_TRIANGLE_STRIP = 5,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_TEXTURE = 0x1702,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LINEAR = 0x2601,
    GL_LINEAR_MIPMAP_NEAREST = 0x2701,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_COLOR_BUFFER_BIT = 0x4000,
    GL_TEXTURE_COORD_ARRAY = 0x8078,
    GL_TEXTURE_MAX_LEVEL = 0x813d
};

enum { HideTiles = 128, SkipCopy = 256, DrawGrid = 512 };
enum { CornerCount = 4, AllLayers = 31, MaxLevel = 1000 };
enum { LevelTiles = 0, FastTiles = 1, TextureTiles = 2, FinishedTiles = 3 };

struct SG3DNewTile {
    SG3DNewTile();
    ~SG3DNewTile();

    SGGlobePosition m_position;
    SG3DPoint m_cell;
};

struct SG3DStripe {
    SG3DStripe(const SGGlobePixelRect &rect, const CHBList<int> &tiles);
    ~SG3DStripe();

    SGGlobePixelRect m_rect;
    CHBList<int> m_tiles;
};

struct SG3DTextureKey {
    SG3DTextureKey(const SG3DPoint &cell, const CHBList<int> &tiles);
    ~SG3DTextureKey();

    SG3DPoint m_cell;
    CHBList<int> m_tiles;
};

class CG3DTextureParts {
public:
    CG3DTextureParts();
    ~CG3DTextureParts();
    int count() const { return m_count; }
    int find(const SG3DTextureKey &part) const __asm__("FUN_0930148c");
    int insert(const SG3DTextureKey &part) __asm__("FUN_09301b3c");
    SG3DTextureKey &operator[](int index) __asm__("FUN_092ff250");

private:
    int m_count;
    int m_4[10];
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
    unsigned m_features;
    int m_1380[3];
    float m_longest;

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
template <> const int &CHBList<int>::operator[](int index) const;
template <> const SG3DPoint &CHBList<SG3DPoint>::operator[](int index) const;
template <> CHBList<SG3DNewTile>::CHBList();
template <> CHBList<SG3DNewTile>::~CHBList();
template <> CHBList<SG3DStripe>::CHBList();
template <> CHBList<SG3DStripe>::~CHBList();
template <> SG3DStripe &CHBList<SG3DStripe>::operator[](int index);
template <> void CHBList<SG3DStripe>::insert(int index, int count, const SG3DStripe *stripes);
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

class CG3DTileDrawer {
public:
    void setTiles(const CGGRTilePointers &tiles) __asm__("FUN_092b35e0");
    void draw(const CGGRTransform &view, const SGStripeCorner *corners, SGGlobeTarget *target, float zoom, float longest, const SG3DViewChanges *changes,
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

static inline const SGGlobePixelOffset &toOffset(const SG3DPoint &cell)
{
    return reinterpret_cast<const SGGlobePixelOffset &>(cell);
}

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCG3DRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

static inline const SGStripeFactory *stripeFactory(const CGImageFactory *factory)
{
    return reinterpret_cast<const SGStripeFactory *>(factory);
}

static inline int widthOf(const SGGlobePoint &size)
{
    return size.m_x;
}

static inline int heightOf(const SGGlobePoint &size)
{
    return size.m_y;
}

static inline int isFirst(int level)
{
    return level == 0;
}

SGGlobePixelRect &unite(SGGlobePixelRect &rect, const SGGlobePixelRect &other) __asm__("FUN_08cf9dd0");

static inline int divideDown(int value, int divisor)
{
    int result = value / divisor;
    if (value < 0)
        result = (value + 1) / divisor - 1;
    return result;
}

int CG3DRenderer::renderStripes(const CGGRTilePointers &tiles, const CG3DCellList &cells, float scale, const SG3DViewChanges &changes, int kind, int isFinal, signed char &remaining)
{
    CHBTrace trace(&traceRenderStripes);
    m_viewChanges = changes;
    CHBList<SG3DNewTile> newTiles;
    int state = kind;
    if (!isFinal) {
        if (kind == FinishedTiles)
            state = m_buffered ? LevelTiles : TextureTiles;
        else
            state = LevelTiles;
    } else if (!m_buffered) {
        if (kind == TextureTiles)
            state = FinishedTiles;
    }
    int level = 0;
    if (kind == FastTiles) {
        hbAssertFailed(5338, fileCG3DRenderer);
        level = m_firstLevel;
    }
    int divisor = 1 << level;
    float factor = 1.0f / divisor;
    CHBList<SG3DStripe> stripes;
    CG3DTextureParts parts;
    SGGlobeTarget *target = m_device;
    if (m_buffered)
        target = &m_target;
    SGGlobePixelRect rect(SGGlobePixelOffset(0, 0), SGGlobePixelOffset(0, 0));
    SGGlobePixelOffset limit(target->m_size.m_x / (m_textureLength / m_grid.columns()) * divisor, target->m_size.m_y / (m_textureLength / m_grid.rows()) * divisor);
    CHBList<int> group;
    for (int i = 0; i < cells.count(); i++) {
        int index = cells[i].x() + cells[i].y() * m_grid.columns();
        SG3DTile &tile = m_tiles[index];
        if ((tile.isVisible() && !isFinal && tile.m_textureState == state && !(tile.m_flags >> 2 & 1)) || (isFinal && (tile.m_flags >> 2 & 1))) {
            if (tile.isUnloaded())
                hbAssertFailed(5382, fileCG3DRenderer);
            const SG3DPoint &position = tile.m_cell;
            if (m_buffered) {
                int x = divideDown(position.m_x, m_grid.columns());
                int y = divideDown(position.m_y, m_grid.rows());
                SG3DPoint cell(x, y);
                int found = parts.find(SG3DTextureKey(cell, CHBList<int>()));
                if (found == -1) {
                    CHBList<int> first;
                    append(first, index);
                    parts.insert(SG3DTextureKey(cell, first));
                } else {
                    append(parts[found].m_tiles, index);
                }
            } else {
                SGGlobePixelRect cell = SGGlobePixelRect(toOffset(position), SGGlobePixelOffset(1, 1));
                SGGlobePixelRect united = rect | cell;
                int columns = m_grid.columns() / m_stripeCount;
                if (rect.m_position.x() / columns == cell.m_position.x() / columns && united.height() <= limit.y() && united.width() <= limit.x()) {
                    rect = united;
                } else {
                    append(stripes, SG3DStripe(rect, group));
                    rect = cell;
                    group.resize(0, 0);
                }
                append(group, index);
            }
        }
    }
    if (m_buffered) {
        for (int i = 0; i < parts.count(); i++) {
            CHBList<int> &partTiles = parts[i].m_tiles;
            SGGlobePixelRect partRect(toOffset(SG3DPoint(0, 0)), SGGlobePixelOffset(0, 0));
            for (int j = 0; j < partTiles.count(); j++)
                unite(partRect, SGGlobePixelRect(toOffset(m_tiles[static_cast<const CHBList<int> &>(partTiles)[j]].m_cell), SGGlobePixelOffset(1, 1)));
            append(stripes, SG3DStripe(partRect, partTiles));
        }
    } else {
        if (rect.width() > 0 && rect.height() > 0)
            append(stripes, SG3DStripe(rect, group));
    }
    CGGlobeMutex *mutex = &target->m_mutex;
    mutex->lock();
    prepareSurface();
    m_context.graphics()->clear();
    if (kind == FinishedTiles && !m_buffered) {
        float vertices[8];
        memcpy(vertices, unitSquare, sizeof vertices);
        glVertexPointer(2, GL_FLOAT, 0, vertices);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnable(GL_TEXTURE_2D);
        for (int j = 0; j < stripes.count(); j++) {
            for (int k = 0; k < stripes[j].m_tiles.count(); k++) {
                SG3DTile &tile = m_tiles[stripes[j].m_tiles[k]];
                if (!m_buffered) {
                    float texelWidth = 2.0f / (m_textureLength / m_stripeCount);
                    float texelHeight = 2.0f / m_textureLength;
                    trace.info(textTilesPerTexture, m_grid.columns());
                    const SG3DPoint &cell = tile.m_cell;
                    int column = wrap(cell.m_x, m_grid.columns());
                    int row = wrap(cell.m_y, m_grid.rows());
                    int stripe = 0;
                    if (m_stripeCount > 1)
                        stripe = column / (m_grid.columns() / m_stripeCount);
                    trace.info(textTextureStripes, m_stripeCount, m_grid.columns(), column, stripe);
                    int x = (int)(column * m_stripeSize.x()) / 2;
                    int y = (int)(row * m_stripeSize.y()) / 2;
                    int width = m_textureLength / m_grid.columns() / 2 + 1;
                    int height = m_textureLength / m_grid.rows() / 2 + 1;
                    int right = m_textureLength / m_stripeCount / 2;
                    int bottom = m_textureLength / 2;
                    if (m_stripeCount > 1)
                        x -= right * stripe;
                    if (width + x > right)
                        width = right - x;
                    if (height + y > bottom)
                        height = bottom - y;
                    trace.info(textTextureSize, x, y, texelWidth, texelHeight);
                    glMatrixMode(GL_TEXTURE);
                    glLoadIdentity();
                    glMatrixMode(GL_MODELVIEW);
                    setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
                    for (int step = 1; step <= m_lastLevel; step++) {
                        float coordinates[8];
                        memset(coordinates, 0, sizeof coordinates);
                        coordinates[0] = x * texelWidth;
                        coordinates[1] = (y + height) * texelHeight;
                        coordinates[2] = x * texelWidth;
                        coordinates[3] = y * texelHeight;
                        coordinates[4] = (x + width) * texelWidth;
                        coordinates[5] = (y + height) * texelHeight;
                        coordinates[6] = (x + width) * texelWidth;
                        coordinates[7] = y * texelHeight;
                        glTexCoordPointer(2, GL_FLOAT, 0, coordinates);
                        if (m_hasLevels) {
                            trace.info(textCopyFrom, step, stripe * (m_lastLevel + 1) + step - 1);
                            glBindTexture(GL_TEXTURE_2D, m_ids[stripe * (m_lastLevel + 1) + step - 1]);
                            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                        } else {
                            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, step - 1);
                            glBindTexture(GL_TEXTURE_2D, m_ids[0]);
                            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
                        }
                        glPushMatrix();
                        glScalef(width, height, 1.0f);
                        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                        glPopMatrix();
                        if (m_hasLevels) {
                            trace.info(textCopyTo, step, stripe * (m_lastLevel + 1) + step);
                            glBindTexture(GL_TEXTURE_2D, m_ids[stripe * (m_lastLevel + 1) + step]);
                            glCopyTexSubImage2D(GL_TEXTURE_2D, 0, x, y, 0, 0, width, height);
                            trace.info(textCopy, x, y, width, height);
                        } else {
                            glCopyTexSubImage2D(GL_TEXTURE_2D, step, x, y, 0, 0, width, height);
                        }
                        x /= 2;
                        y /= 2;
                        right /= 2;
                        bottom /= 2;
                        width = width / 2 + 1;
                        height = height / 2 + 1;
                        if (width + x > right)
                            width = right - x;
                        if (height + y > bottom)
                            height = bottom - y;
                        texelWidth *= 2;
                        texelHeight *= 2;
                    }
                    remaining--;
                }
                tile.m_textureState = FinishedTiles;
                tile.m_flags &= ~SG3DTile::Visible;
                tile.m_flags &= ~SG3DTile::Hidden;
            }
        }
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        if (!m_hasLevels)
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, MaxLevel);
        glDisable(GL_TEXTURE_2D);
        m_context.m_surface->deactivate();
        mutex->unlock();
        return 1;
    }
    for (int j = 0; j < stripes.count(); j++) {
        CGGRTilePointers visible;
        unsigned count = tiles.count();
        for (unsigned i = 0; i < count; i++) {
            SGGlobePosition topLeft = toTransform(tiles[i]->m_transform) * SGGlobePosition(tiles[i]->m_limits.m_from.x(), tiles[i]->m_limits.m_from.y());
            SGGlobePosition bottomRight = toTransform(tiles[i]->m_transform) * SGGlobePosition(tiles[i]->m_limits.m_to.x(), tiles[i]->m_limits.m_to.y());
            SGGRPoint size = toPoint(bottomRight) - toPoint(topLeft);
            SGGlobeArea area = areaBetween(topLeft, reinterpret_cast<const SGStripeSize &>(size));
            SGGlobePixelRect stripeRect(stripes[j].m_rect);
            area.intersect(SGGlobeArea(SGGlobePosition(stripeRect.m_position.x() * m_tileWidth + m_heightArea.x(), stripeRect.m_position.y() * m_tileHeight + m_heightArea.y()), SGGlobePosition(m_tileWidth * stripeRect.width(), m_tileHeight * stripeRect.height())));
            if (isEmpty(area) <= 0)
                visible.append(tiles[i]);
        }
        reinterpret_cast<CG3DTileDrawer &>(m_surfaces).setTiles(visible);
        SGGlobePixelRect stripeRect(stripes[j].m_rect);
        SGGlobeArea area(SGGlobePosition(stripeRect.m_position.x() * m_tileWidth + m_heightArea.x(), stripeRect.m_position.y() * m_tileHeight + m_heightArea.y()), SGGlobePosition(m_tileWidth * stripeRect.width(), m_tileHeight * stripeRect.height()));
        int stripeColumns = m_grid.columns() / m_stripeCount;
        int stripeColumn = wrap(stripeRect.m_position.x(), stripeColumns);
        glScalef(factor, factor, 1.0f);
        CGGRTransform transform;
        double offset = 0;
        double stretch = 1.0;
        if (m_stripeCount != 1) {
            double length = m_textureLength / 8;
            offset = scale / length * (1.0 - stripeColumn * 2.0 / stripeColumns);
            stretch = (length - 2.0) / length;
        }
        transform.translate(SGGRPoint(offset - area.left(), -area.top()));
        transform.stretch(stretch * scale, scale);
        if (m_buffered) {
            SGGlobeVector corner(area.left(), area.top());
            int x = stripes[j].m_rect.m_position.x();
            int y = stripes[j].m_rect.m_position.y();
            x = wrap(x, m_grid.columns());
            y = wrap(y, m_grid.rows());
            x = (int)(x * m_stripeSize.x());
            y = (int)(y * m_stripeSize.y());
            const SGGlobePoint &size = m_target.m_size;
            int width = (widthOf(size) * stripes[j].m_rect.width() - 1) / m_grid.columns() + 1;
            int height = (heightOf(size) * stripes[j].m_rect.height() - 1) / m_grid.rows() + 1;
            trace.info(textRects, stripes[j].m_rect.width(), stripes[j].m_rect.height(), m_grid.columns(), m_grid.rows(), m_level, x, y, width, height);
            glViewport(x, y, width, height);
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            setOrthogonalProjection(0.0f, width, 0.0f, height, -1.0f, 1.0f);
            glMatrixMode(GL_MODELVIEW);
        }
        glClear(GL_COLOR_BUFFER_BIT);
        SGStripeCorner corners[CornerCount];
        invertCorners(reinterpret_cast<SGGRPoint *>(corners), transform, 0, 0, area.m_size.x() * scale, area.m_size.y() * scale);
        transform.stretch(1.0, m_heightArea.width() / m_heightArea.height() / m_stripeSize.x() * m_stripeSize.y());
        if ((terrainOptions & HideTiles) <= 0 && (!m_buffered || isFirst(level))) {
            float zoom = m_styles ? m_viewScale : 0;
            if (m_styles && m_styles->m_396 && m_592) {
                int textureLevel = stripeFactory(m_context.m_factory)->level();
                float longest = stripeFactory(m_context.m_factory)->m_longest;
                unsigned features = stripeFactory(m_context.m_factory)->m_features;
                reinterpret_cast<CG3DTileDrawer &>(m_surfaces).draw(transform, corners, target, zoom, longest, &m_viewChanges, m_painter, 0, 0,
                    textureLevel, 0, m_592, m_styles->m_viewKind, features);
                checkError(trace, 5822);
            } else {
                int textureLevel = stripeFactory(m_context.m_factory)->level();
                float longest = stripeFactory(m_context.m_factory)->m_longest;
                unsigned features = stripeFactory(m_context.m_factory)->m_features;
                reinterpret_cast<CG3DTileDrawer &>(m_surfaces).draw(transform, corners, target, zoom, longest, &m_viewChanges, m_painter, 0, 0,
                    textureLevel, 0, 0, AllLayers, features);
                checkError(trace, 5842);
            }
        }
        glScalef(1.0f / factor, 1.0f / factor, 1.0f);
        if ((terrainOptions & DrawGrid) > 0) {
            int columns = (int)(area.m_size.x() * scale / 20.0f);
            int rows = (int)(area.m_size.y() * scale / 12.96f);
            glColor4f(0, 0, 0, 0.05f);
            int lines = columns + rows;
            glEnable(GL_BLEND);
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
            checkError(trace, 5882);
            glVertexPointer(2, vertexType, 0, points);
            glDrawArrays(GL_LINES, 0, lines * 2);
            checkError(trace, 5885);
            delete[] points;
            glDisable(GL_BLEND);
        }
        if (m_buffered) {
            for (int y = stripeRect.m_position.y(); y < stripeRect.bottom(); y++) {
                for (int x = stripeRect.m_position.x(); x < stripeRect.right(); x++) {
                    SG3DPoint cell(x, y);
                    SG3DTile &tile = m_tiles[wrap(x, m_grid.columns()) + wrap(y, m_grid.rows()) * m_grid.columns()];
                    if (!(tile.m_cell == cell) || tile.m_level != m_level) {
                        tile.m_position = SGGlobePosition(x * m_tileWidth + m_heightArea.x(), y * m_tileHeight + m_heightArea.y());
                        tile.m_flags = SG3DTile::Changed;
                        tile.m_state = 0;
                        tile.m_32 = -1;
                        tile.m_cell = cell;
                        tile.m_level = m_level;
                    }
                    if (area.left() > tile.m_position.x() || !(area.right() > tile.m_position.x()))
                        hbAssertFailed(5928, fileCG3DRenderer);
                    if (area.top() > tile.m_position.y() || !(area.bottom() > tile.m_position.y()))
                        hbAssertFailed(5930, fileCG3DRenderer);
                    if (area.top() > tile.m_position.y() || !(area.bottom() > tile.m_position.y()))
                        hbAssertFailed(5932, fileCG3DRenderer);
                    tile.m_flags &= ~SG3DTile::Locked;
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
                    if (tile.m_flags >> 4 & 1)
                        hbAssertFailed(5976, fileCG3DRenderer);
                    if (covered * 1.0001 > tileSize)
                        tile.m_flags |= SG3DTile::Locked;
                    if (covered > tileSize)
                        trace.info(textArea, covered, tileSize, (covered / tileSize - 1.0) * 100.0);
                    tile.m_textureState = FinishedTiles;
                    tile.m_flags &= ~SG3DTile::Visible;
                    tile.m_flags &= ~SG3DTile::Hidden;
                }
            }
        } else {
            for (int k = 0; k < stripes[j].m_tiles.count(); k++) {
                SG3DTile &tile = m_tiles[stripes[j].m_tiles[k]];
                if (tile.isUnchecked())
                    hbAssertFailed(6013, fileCG3DRenderer);
                if (area.left() > tile.m_position.x() || !(area.right() > tile.m_position.x()))
                    hbAssertFailed(6015, fileCG3DRenderer);
                if (area.top() > tile.m_position.y() || !(area.bottom() > tile.m_position.y()))
                    hbAssertFailed(6017, fileCG3DRenderer);
                if (area.top() > tile.m_position.y() || !(area.bottom() > tile.m_position.y()))
                    hbAssertFailed(6019, fileCG3DRenderer);
                int columns = m_grid.columns();
                if (m_stripeCount != 1)
                    columns /= m_stripeCount;
                int x = (int)((tile.m_position.x() - area.left()) / m_tileWidth + 0.5) * (m_textureLength / m_stripeCount) / (columns * divisor);
                int y = (int)((tile.m_position.y() - area.top()) / m_tileHeight + 0.5) * m_textureLength / (m_grid.rows() * divisor);
                trace.info(textDivisor, columns, x, y);
                checkError(trace, 6041);
                int stripe = 0;
                if (m_stripeCount > 1)
                    stripe = wrap(tile.m_cell.m_x, m_grid.columns()) / (m_grid.columns() / m_stripeCount);
                glBindTexture(GL_TEXTURE_2D, m_ids[stripe * (m_lastLevel + 1) + level]);
                trace.info(textStripe, stripe, level, stripe * (m_lastLevel + 1) + level);
                checkError(trace, 6051);
                if ((terrainOptions & SkipCopy) <= 0) {
                    const SG3DPoint &cell = tile.m_cell;
                    int toX = wrap(cell.m_x, columns) * m_textureLength / (columns * divisor) / m_stripeCount;
                    int toY = wrap(cell.m_y, m_grid.rows()) * m_textureLength / (m_grid.rows() * divisor);
                    trace.info(textOffset, toX, toY);
                    if (!m_buffered) {
                        checkError(trace, 6069);
                        glCopyTexSubImage2D(GL_TEXTURE_2D, 0, toX, toY, x, y, ((int)ceil(m_stripeSize.x()) - 1) / divisor + 1, ((int)ceil(m_stripeSize.y()) - 1) / divisor + 1);
                        trace.info(textTileSize, m_stripeSize.x(), m_stripeSize.y());
                        trace.info(textSize, ((int)ceil(m_stripeSize.x()) - 1) / divisor + 1, ((int)ceil(m_stripeSize.y()) - 1) / divisor + 1);
                        checkError(trace, 6090);
                    }
                }
                remaining--;
                if (kind != FastTiles) {
                    tile.m_flags &= ~SG3DTile::Locked;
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
                    if (tile.m_flags >> 4 & 1)
                        hbAssertFailed(6279, fileCG3DRenderer);
                    if (covered * 1.0001 > tileSize)
                        tile.m_flags |= SG3DTile::Locked;
                }
                if (isFinal)
                    tile.m_flags &= ~SG3DTile::Hidden;
                tile.m_textureState = kind;
            }
        }
    }
    if (m_context.graphics()->clientVersion() == CGAGLBase::PbufferMode || !m_context.graphics()->clientVersion())
        glFinish();
    m_context.m_surface->deactivate();
    mutex->unlock();
    return 1;
}
