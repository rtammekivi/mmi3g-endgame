/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacNameTables.h"

int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
char *xacGetNameChunk(int chunk) __asm__("FUN_08eb3c24");
void xacGetLetters(int chunk, int kind, short *first, short *second) __asm__("FUN_08ea4090");
int xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacGetChunkTables(int chunk, SXacChunkTables *info) __asm__("FUN_0827f8f4");

int xacGetChunkTables(int chunk, SXacChunkTables *info)
{
    short letters[2];
    char *data;
    char *start;
    if (!info)
        return -1;
    if (chunk < 0 || chunk >= xacGetStreetChunkCount())
        return -1;
    start = xacGetNameChunk(chunk);
    if (start) {
        data = start;
        info->m_version = XAC_SHORT(data + 20);
        if (info->m_version > 1) {
            xacGetLetters(chunk, 1, letters, &info->m_letters);
            if (!letters[0] && !info->m_letters)
                return -1;
            info->m_chunk = chunk;
            info->m_nameCount = xacReadLong(data + 24);
            info->m_nameOffset = xacReadLong(data + 28);
            info->m_names = data + info->m_nameOffset;
            info->m_indexCount = xacReadLong(data + 36);
            info->m_indexOffset = xacReadLong(data + 40);
            info->m_index = data + info->m_indexOffset;
            return 0;
        }
    }
    return -1;
}
