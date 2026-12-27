/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-regmove */

#include "xacTrace.h"

typedef struct {
    short m_version;
    short m_offset;
    short m_size;
    short m_layer;
} SXacLayerTable;

extern const char s_noLayerChunk[] __asm__("s_0943731c");
extern const char s_wrongLayer[] __asm__("s_09437358");

int xacGetLayerTable(const char *chunk, int layer, SXacLayerTable *table) __asm__("FUN_08280c98");

int xacGetLayerTable(const char *chunk, int layer, SXacLayerTable *table)
{
    char versionHigh;
    char versionLow;
    char layerHigh;
    char layerLow;
    if (!chunk) {
        xacTrace(s_noLayerChunk);
        return -1;
    }
    chunk += 20;
    versionHigh = *chunk++;
    versionLow = *chunk++;
    table->m_version = versionHigh << 8 | (unsigned char)versionLow;
    layerHigh = *chunk++;
    layerLow = *chunk;
    table->m_layer = layerHigh << 8 | (unsigned char)layerLow;
    table->m_offset = 24;
    table->m_size = 44;
    if (table->m_layer != layer) {
        xacTrace(s_wrongLayer);
        return -1;
    }
    return 0;
}
