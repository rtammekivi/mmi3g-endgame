/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */

#include "xacEndian.h"
#include "xacTrace.h"

typedef struct {
    SXacPlace m_places[1000];
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_width;
    int m_height;
    int m_columns;
    int m_rows;
    int m_isReady;
    int m_next;
    int m_count;
} SXacGridPlaces;

extern char g_gridLock[] __asm__("d_094377a0");
extern const char s_noGridHeader[] __asm__("s_09436e54");
extern const char s_badGridHeader[] __asm__("s_09436e90");
extern const char s_badGridSize[] __asm__("s_09436ed0");
extern const char s_outsideGrid[] __asm__("s_09436f18");
extern const char s_badCachedLayer[] __asm__("s_09436f50");
extern const char s_noGridEntry[] __asm__("s_09436f98");
extern const char s_badGridLayer[] __asm__("s_09436fd8");

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacReadGrid(int offset, int size, char *data) __asm__("FUN_08eb36b4");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
int xacGetGridLayer(int x, int y, int columns, int rows) __asm__("FUN_0827faa8");

int xacGetGridLayer(int x, int y, int columns, int rows)
{
    char header[56];
    char entry[2];
    int result = -1;
    SXacGridPlaces *cache;
    int left, bottom, right, top, width, height;
    int pointX, pointY;
    int column, row;
    int i;
    int layer;

    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    cache = (SXacGridPlaces *)&state->m_places;
    xacLock(g_gridLock);
    if (!cache->m_isReady) {
        if (xacReadGrid(0, 56, header)) {
            xacTrace(s_noGridHeader);
            goto done;
        }
        cache->m_left = xacReadLong(header + 24);
        cache->m_bottom = xacReadLong(header + 28);
        cache->m_right = xacReadLong(header + 32);
        cache->m_top = xacReadLong(header + 36);
        cache->m_columns = xacReadLong(header + 40);
        cache->m_rows = xacReadLong(header + 44);
        cache->m_width = xacReadLong(header + 48);
        cache->m_height = xacReadLong(header + 52);
        cache->m_next = 0;
        cache->m_count = 0;
        if (cache->m_left >= cache->m_right ||
            cache->m_bottom >= cache->m_top || cache->m_columns <= 0 ||
            cache->m_rows <= 0 || cache->m_width <= 1 ||
            cache->m_height <= 1) {
            xacTrace(s_badGridHeader);
            goto done;
        }
        column = cache->m_columns -
                 (cache->m_right - cache->m_left + 1) / cache->m_width - 1;
        row = cache->m_rows -
              (cache->m_top - cache->m_bottom + 1) / cache->m_height - 1;
        if (column * column + row * row > 8) {
            xacTrace(s_badGridSize);
            goto done;
        }
        cache->m_isReady = 1;
    }
    left = cache->m_left;
    right = cache->m_right;
    bottom = cache->m_bottom;
    top = cache->m_top;
    width = cache->m_width;
    height = cache->m_height;
    pointX = x;
    pointY = y;
    if (columns)
        pointX = columns * width + x;
    if (rows)
        pointY = rows * height + y;
    if (pointX < left)
        pointX = left;
    if (pointX > right)
        pointX = right;
    if (pointY < bottom)
        pointY = bottom;
    if (pointY > top)
        pointY = top;
    column = (pointX - left) / width;
    row = (pointY - bottom) / height;
    if (column < 0)
        goto outside;
    if (column >= cache->m_columns)
        goto outside;
    if (row < 0)
        goto outside;
    if (row > cache->m_rows) {
    outside:
        xacTrace(s_outsideGrid);
        goto done;
    }
    for (i = cache->m_next - 1; i >= 0; i--) {
        layer = cache->m_places[i].m_layer;
        if (layer != -1 && cache->m_places[i].m_x == column && cache->m_places[i].m_y == row) {
            if (layer < -2 || layer >= xacGetStreetChunkCount()) {
                xacTrace(s_badCachedLayer, layer);
                goto done;
            }
            xacUnlock(g_gridLock, 2654);
            return cache->m_places[i].m_layer;
        }
    }
    for (i = cache->m_count - 1; i >= cache->m_next; i--) {
        layer = cache->m_places[i].m_layer;
        if (layer != -1 && cache->m_places[i].m_x == column && cache->m_places[i].m_y == row) {
            if (layer < -2 || layer >= xacGetStreetChunkCount()) {
                xacTrace(s_badCachedLayer, layer);
                goto done;
            }
            xacUnlock(g_gridLock, 2670);
            return cache->m_places[i].m_layer;
        }
    }
    if (xacReadGrid((column * cache->m_rows + row) * 2 + 56, 2, entry)) {
        xacTrace(s_noGridEntry);
        goto done;
    }
    result = XAC_SHORT(entry);
    if (result < -3 || result >= xacGetStreetChunkCount()) {
        xacTrace(s_badGridLayer, result);
        goto done;
    }
    cache->m_places[cache->m_next].m_layer = result;
    cache->m_places[cache->m_next].m_x = column;
    cache->m_places[cache->m_next].m_y = row;
    cache->m_next++;
    if (cache->m_next > 999)
        cache->m_next = 0;
    if (cache->m_count <= 999)
        cache->m_count++;
done:
    xacUnlock(g_gridLock, 2706);
    return result;
}
