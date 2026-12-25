/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 ceilf=0x0804c594 __sdivsi3_i4=0x08048e3c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CGTileAreaC1ERK11CGTilePointS2_=0x080bc2a0 _ZN11CGTileAreasC1Ev=0x09323540 _ZN11CGTileAreasD1Ev=0x09323aec _ZN13CGTileIndicesC1Ei=0x080728b0 _ZN13CGTileIndicesD1Ev=0x080728e0 */
#include "CGTexTileRenderer.h"
#include "CHBTrace.h"

extern "C" float ceilf(float value);

extern const CHBTraceInfo traceRenderTiles __asm__("d_09d8a66c");
extern const char textNeedToRender[] __asm__("s_09a0e7c4");

struct CGTileAreas {
    CGTileAreas();
    ~CGTileAreas();
    CGTileArea &operator[](int index) __asm__("FUN_09324614");
    void insert(int index, int n, const CGTileArea *areas) __asm__("FUN_09325ae4");
    void append(const CGTileArea &area) { insert(m_count, 1, &area); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTileArea *m_data;
    int m_default[4];
};

struct CGTileIndices : CGTileIndexList {
    CGTileIndices(int capacity);
    ~CGTileIndices();
};

static inline int minimum(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

static inline int maximum(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

static inline void splitWidth(CGTileAreas &areas, int i, int width)
{
    CGTilePoint corner(areas[i].left() + width, areas[i].top());
    CGTilePoint size(areas[i].width() - width, areas[i].height());
    areas[i].setWidth(width);
    areas.append(CGTileArea(corner, size));
}

static inline void splitHeight(CGTileAreas &areas, int i, int height)
{
    CGTilePoint corner(areas[i].left(), areas[i].top() + height);
    CGTilePoint size(areas[i].width(), areas[i].height() - height);
    areas[i].setHeight(height);
    areas.append(CGTileArea(corner, size));
}

void CGTexTileRenderer::renderTiles(const CGTileIndexList &indices, const int &isCancelled, int limit, float zoom, float scale, void *styles,
                                    int isPrefetched, int markers, int tileKind, int isForced)
{
    CHBTrace trace(&traceRenderTiles);
    if (indices.count()) {
        int i;
        int border = getBorderSize();
        CGTileVector pixels((float)(m_textureSize - border) / m_tileSize.width(),
                            (float)(m_textureSize - border) / m_tileSize.height());
        int left, top, right, bottom;
        left = m_tiles[indices[0]].m_area.left();
        top = m_tiles[indices[0]].m_area.top();
        bottom = top;
        right = left;
        for (i = 1; i < indices.count(); i++) {
            const CGTileArea &area = m_tiles[indices[i]].m_area;
            left = minimum(left, area.left());
            int y = area.top();
            top = minimum(top, y);
            right = maximum(right, area.left());
            bottom = maximum(bottom, y);
        }
        right += m_tileSize.width();
        bottom += m_tileSize.height();
        CGTileArea bounds(CGTilePoint(left, top), CGTilePoint(right - left, bottom - top));
        trace.info(textNeedToRender, bounds.left(), bounds.top(), bounds.right(), bounds.bottom());
        CGTileAreas areas;
        areas.append(bounds);
        int tileCount = bounds.width() / m_tileSize.width() * (bounds.height() / m_tileSize.height());
        if (2 * indices.count() < tileCount) {
            if (bounds.width() > bounds.height()) {
                int width = bounds.width() / 2 / m_tileSize.width() * m_tileSize.width();
                splitWidth(areas, 0, width);
            } else {
                int height = bounds.height() / 2 / m_tileSize.height() * m_tileSize.height();
                splitHeight(areas, 0, height);
            }
        }
        int maximumWidth = (int)(m_surface->m_size.x() / pixels.x() + 0.5f);
        for (i = 0; i < areas.count(); i++) {
            if (areas[i].width() > maximumWidth) {
                int width = maximumWidth / m_tileSize.width() * m_tileSize.width();
                splitWidth(areas, i, width);
            }
        }
        int maximumHeight = (int)(m_surface->m_size.y() / pixels.y() + 0.5f);
        for (i = 0; i < areas.count(); i++) {
            if (areas[i].height() > maximumHeight) {
                int height = maximumHeight / m_tileSize.height() * m_tileSize.height();
                splitHeight(areas, i, height);
            }
        }
        int remaining;
        if (limit)
            remaining = minimum(limit, areas.count());
        else
            remaining = areas.count();
        for (i = 0; i < areas.count() && remaining > 0; i++) {
            CGTileIndices selected(indices.count());
            int first = areas[i].right();
            int firstRow = areas[i].bottom();
            int last = areas[i].left() - m_tileSize.width();
            int lastRow = areas[i].top() - m_tileSize.height();
            for (int j = 0; j < indices.count(); j++) {
                int index = indices[j];
                if (areas[i].left() <= m_tiles[index].m_area.left() && m_tiles[index].m_area.left() < areas[i].right()
                    && areas[i].top() <= m_tiles[index].m_area.top() && m_tiles[index].m_area.top() < areas[i].bottom()) {
                    selected.append(index);
                    const CGTileArea &area = m_tiles[indices[j]].m_area;
                    first = minimum(first, area.left());
                    firstRow = minimum(firstRow, area.top());
                    last = maximum(last, area.left());
                    lastRow = maximum(lastRow, area.top());
                }
            }
            last += m_tileSize.width();
            lastRow += m_tileSize.height();
            float widthScale = (float)m_tileSize.width() / m_textureSize;
            float heightScale = (float)m_tileSize.height() / m_textureSize;
            if (border == 1)
                border = 0;
            CGTileArea &area = areas[i];
            area = CGTileArea(CGTilePoint(first, firstRow),
                                  CGTilePoint(last - first + (int)ceilf(border * widthScale),
                                              lastRow - firstRow + (int)ceilf(border * heightScale)));
            if (selected.count()) {
                CGTileArea &chosen = areas[i];
                renderArea(selected, chosen, pixels, isCancelled, zoom, scale, styles, isPrefetched, markers, tileKind, isForced);
                remaining--;
            }
        }
    }
}
