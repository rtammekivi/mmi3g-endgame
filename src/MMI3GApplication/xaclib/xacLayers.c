/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/xaclib */

#include "xacEndian.h"
#include "xacTrace.h"

typedef struct {
    short m_layer;
    short m_offset;
    short m_size;
} SXacLayerTable;

typedef struct {
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    short m_width;
    short m_height;
    int m_blocks;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
} SXacLayerEntry;

typedef struct {
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
} SXacBox;

extern const char s_noChunk[] __asm__("s_09437394");
extern const char s_badIndex[] __asm__("s_094373cc");
extern const char s_badLayer[] __asm__("s_09437404");
extern char g_layerMutex[] __asm__("d_094378f0");

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
const char *xacGetLayerChunk(int layer) __asm__("FUN_08eb37e8");
int xacGetLayerTable(const char *chunk, int layer, SXacLayerTable *table) __asm__("FUN_08280c98");
int xacGetLayerEntry(int index, int layer, SXacLayerEntry *entry) __asm__("FUN_08280d00");
int xacGetLayerBox(int index, int layer, int *left, int *top, int *right, int *bottom) __asm__("FUN_08ea3f8c");
void xacReadLayerBlock(int index, int layer, short *count, void *blocks) __asm__("FUN_08ea4090");
int xacNextLayerBlock(short *index, short *layer, void *blocks, short *count,
                      const SXacBox *box) __asm__("FUN_08280e54");

int xacGetLayerEntry(int index, int layer, SXacLayerEntry *entry)
{
    SXacLayerTable table;
    const char *data;
    int result;
    xacLock(g_layerMutex);
    data = xacGetLayerChunk(layer);
    if (!data) {
        xacTrace(s_noChunk);
        result = -1;
    } else if (index < 0 || index >= xacGetStreetChunkCount()) {
        xacTrace(s_badIndex);
        result = -1;
    } else if ((unsigned short)(layer - 1) > 3) {
        xacTrace(s_badLayer);
        result = -1;
    } else {
        if (xacGetLayerTable(data, layer, &table)) {
            result = -1;
        } else {
            data += table.m_offset;
            data += table.m_size * (short)index;
            entry->m_left = xacReadLong(data);
            entry->m_bottom = xacReadLong(data + 4);
            entry->m_right = xacReadLong(data + 8);
            entry->m_top = xacReadLong(data + 12);
            entry->m_width = XAC_SHORT(data + 16);
            entry->m_height = XAC_SHORT(data + 18);
            entry->m_blocks = xacReadLong(data + 20);
            entry->m_24 = xacReadLong(data + 24);
            entry->m_28 = xacReadLong(data + 28);
            entry->m_32 = xacReadLong(data + 32);
            entry->m_36 = xacReadLong(data + 36);
            entry->m_40 = xacReadLong(data + 40);
            result = 0;
        }
    }
    result = (short)result;
    xacUnlock(g_layerMutex, 4689);
    return result;
}

int xacNextLayerBlock(short *index, short *layer, void *blocks, short *count, const SXacBox *box)
{
    SXacBox area;
    short chunkCount = xacGetStreetChunkCount();
    if (chunkCount == -1)
        return -1;
    if (*index < 0 || *index >= chunkCount)
        return -1;
    if ((unsigned)*layer > 4)
        return -1;
    do {
        do {
            ++*layer;
            if (*layer > 4) {
                *layer = 1;
                ++*index;
                if (*index >= chunkCount)
                    return -1;
            }
            if (!box || *layer != 1)
                break;
            if (!xacGetLayerBox(*index, 1, &area.m_right, &area.m_top, &area.m_left, &area.m_bottom) &&
                area.m_right <= box->m_right && area.m_left >= box->m_left && area.m_top <= box->m_top &&
                area.m_bottom >= box->m_bottom)
                break;
            *layer = 4;
        } while (1);
        xacReadLayerBlock(*index, *layer, count, blocks);
    } while (*count == 0);
    return 0;
}
