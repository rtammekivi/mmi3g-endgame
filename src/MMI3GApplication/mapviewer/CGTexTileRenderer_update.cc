/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGTileIndicesC1Ev=0x08099b5c _ZN13CGTileIndicesD1Ev=0x080728e0 _ZN12CGTilePlacesC1Ev=0x08d12aa8 _ZN12CGTilePlacesD1Ev=0x08d12e04 ceilf=0x0804c594 */
#include "CGTexTileRenderer.h"
#include "CHBTrace.h"

extern "C" {
float ceilf(float value);
float squareRoot(float value) __asm__("FUN_08049788");
}

extern const CHBTraceInfo traceUpdateTiles __asm__("d_09d8a69c");
extern const char textPosition[] __asm__("s_09a0e640");
extern const char textViewArea[] __asm__("s_09a0e65c");
extern const char textCorner[] __asm__("s_09a0e668");
extern const char textOutside[] __asm__("s_09a0e674");
extern const char textIntersects[] __asm__("s_09a0e680");
extern const char textTile[] __asm__("s_09a0e68c");
extern const char textNotReady[] __asm__("s_09a0e698");
extern const char textNeedToUpdate[] __asm__("s_09a0e6a4");
extern const char textInvisible[] __asm__("s_09a0e6d0");
extern const char textPrefetchArea[] __asm__("s_09a0e6ec");
extern const char textPrefetched[] __asm__("s_09a0e6fc");
extern const char textPrefetching[] __asm__("s_09a0e71c");
extern const char textNotPrefetched[] __asm__("s_09a0e734");
extern const char textNoFreeTexture[] __asm__("s_09a0e75c");
extern const char textWillUpdate[] __asm__("s_09a0e770");
extern const char textDoesNotFit[] __asm__("s_09a0e790");

struct CGTileIndices : CGTileIndexList {
    CGTileIndices();
    ~CGTileIndices();
    void reserve(int capacity) __asm__("FUN_0806de0c");
};

struct CGTilePlaces {
    CGTilePlaces();
    ~CGTilePlaces();
    CGTilePoint &operator[](int index) __asm__("FUN_08d136b0");
    void insert(int index, int n, const CGTilePoint *points) __asm__("FUN_08d16108");
    void append(const CGTilePoint &point) { insert(m_count, 1, &point); }
    int count() const { return m_count; }

    int m_count;
    int m_values[4];
};

struct CGTileNormal : CGTileVector {
    CGTileNormal() : CGTileVector(0, 0) {}
    ~CGTileNormal() {}
};

static inline float roundedLength(const CGTileVector &vector)
{
    return ceilf(squareRoot(vector.x() * vector.x() + vector.y() * vector.y()));
}

int CGTexTileRenderer::update(CGTileContentRenderer *contentRenderer, const CGTileVector *corners,
                              const CGTileVector *prefetchCorners, const CGTilePoint &position,
                              const CGTilePoint &direction, const int &isCancelled, int limit, float zoom, float scale,
                              void *styles, int markers, int tileKind, int isForced)
{
    CHBTrace trace(&traceUpdateTiles);
    trace.info(textPosition, position.x(), position.y(), direction.x(), direction.y());
    m_contentRenderer = contentRenderer;
    setView(corners, prefetchCorners);
    for (int i = 0; i < m_tiles.count(); i++)
        m_tiles[i].m_flags.reset(4);
    if (int hasCorners = (corners != 0) & (prefetchCorners != 0)) {
        int left = m_viewArea.m_corner.m_x;
        int top = m_viewArea.m_corner.m_y;
        int columns = m_viewArea.m_size.m_width;
        int rows = m_viewArea.m_size.m_height;
        trace.info(textViewArea);
        CGTileNormal normals[4];
        for (int i = 0; i <= 3; i++) {
            CGTileVector side = corners[(i + 1) % 4] - corners[i];
            float factor = 1.0f / roundedLength(side);
            CGTileNormal &normal = normals[i];
            normal.m_x = side.y() * factor;
            normal.m_y = -side.x() * factor;
            trace.info(textCorner, corners[i].x(), corners[i].y());
        }
        CGTileIndices tiles;
        tiles.reserve(rows * columns);
        float halfWidth = m_tileSize.width() * 0.5f;
        float halfHeight = m_tileSize.height() * 0.5f;
        float radius = ceilf(squareRoot(halfWidth * halfWidth + halfHeight * halfHeight));
        CGTileVector start(position.x(), position.y());
        CGTileVector heading(direction.x(), direction.y());
        CGTilePlaces missing;
        for (int row = 0; row < rows; row++) {
            for (int column = 0; column < columns; column++) {
                int x = column + left;
                int y = row + top;
                CGTilePoint corner(x * m_tileSize.width(), y * m_tileSize.height());
                int isOutside = isVisible(corner, corners, normals, radius);
                isOutside ^= 1;
                if (trace.isEnabled(0x40))
                    trace.debug(textTile, x, y, isOutside ? textOutside : textIntersects);
                if (!isOutside) {
                    int index = findTile(CGTilePoint(x, y));
                    if (index >= 0 && m_tiles[index].m_area.m_corner == corner) {
                        m_tiles[index].m_flags.set(3);
                    } else {
                        missing.append(CGTilePoint(x, y));
                        trace.info(textNeedToUpdate, index, x, y, textNotReady);
                    }
                }
            }
        }
        for (int i = 0; i < m_tiles.count(); i++) {
            CGTextureTile &tile = m_tiles[i];
            if (tile.isNeeded()) {
                tile.m_flags.reset(2);
            } else {
                trace.info(textInvisible, i);
                tile.m_flags.reset(1);
            }
        }
        bool isPrefetching = false;
        if (missing.count() == 0) {
            CGTileNormal normals[4];
            trace.info(textPrefetchArea);
            for (int i = 0; i <= 3; i++) {
                CGTileVector side = prefetchCorners[(i + 1) % 4] - prefetchCorners[i];
                float factor = 1.0f / roundedLength(side);
                CGTileNormal &normal = normals[i];
                normal.m_x = side.y() * factor;
                normal.m_y = -side.x() * factor;
                trace.info(textCorner, prefetchCorners[i].x(), prefetchCorners[i].y());
            }
            for (int row = 0; row < rows; row++) {
                for (int column = 0; column < columns; column++) {
                    CGTilePoint corner((column + left) * m_tileSize.width(), (row + top) * m_tileSize.height());
                    int x = column + left;
                    int y = row + top;
                    int isOutside = isVisible(corner, prefetchCorners, normals, radius);
                    isOutside ^= 1;
                    if (trace.isEnabled(0x40))
                        trace.debug(textTile, x, y, isOutside ? textOutside : textIntersects);
                    if (!isOutside) {
                        int index = findTile(CGTilePoint(x, y));
                        if (index >= 0 && m_tiles[index].m_area.m_corner == corner) {
                            m_tiles[index].m_flags.set(10);
                            trace.info(textPrefetched, index, x, y);
                        } else {
                            missing.append(CGTilePoint(x, y));
                            trace.info(textPrefetching, index, x, y);
                            isPrefetching = 1;
                        }
                    }
                }
            }
            for (int i = 0; i < m_tiles.count(); i++) {
                CGTextureTile &tile = m_tiles[i];
                if (tile.isNeeded()) {
                    tile.m_flags.reset(2);
                } else {
                    trace.info(textNotPrefetched, i);
                    tile.m_flags.reset(8);
                }
            }
        }
        for (int i = 0; i < missing.count(); i++) {
            int index = getFreeBufferTexture(!isPrefetching);
            if (index < 0) {
                trace.error(textNoFreeTexture);
            } else {
                const CGTilePoint &place = missing[i];
                int cell = tileIndex(place);
                trace.info(textWillUpdate, cell, place.x(), place.y(), index);
                if (cell >= 0) {
                    CGTilePoint corner(place.x() * m_tileSize.width(), place.y() * m_tileSize.height());
                    CGTextureTile &tile = m_tiles[index];
                    m_grid[cell] = index;
                    tile.m_area.set(corner, m_tileSize);
                    tile.m_flags.set(16);
                    tiles.append(index);
                } else {
                    trace.error(textDoesNotFit, place.x(), place.y());
                }
            }
        }
        if (tiles.count() > 0)
            renderTiles(tiles, isCancelled, isPrefetching ? 1 : limit, zoom, scale, styles, isPrefetching, markers, tileKind,
                        isForced);
        const CGTileIndexList &rendered = tiles;
        for (int i = 0; i < rendered.count(); i++) {
            int index = rendered[i];
            if (!m_tiles[index].isUsed())
                resetTile(index);
        }
    }
    m_contentRenderer = 0;
    return 1;
}
