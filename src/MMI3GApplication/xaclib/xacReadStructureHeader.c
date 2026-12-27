/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-regmove */

#include "xacTrace.h"

typedef struct {
    short m_version;
    short m_offset;
    short m_size;
} SXacStructureHeader;

extern const char s_noStructureChunk[] __asm__("s_09437240");
extern const char s_badStructureVersion[] __asm__("s_09437274");

int xacReadStructureHeader(const char *chunk, SXacStructureHeader *header) __asm__("FUN_08280a5c");

int xacReadStructureHeader(const char *chunk, SXacStructureHeader *header)
{
    char versionHigh;
    char versionLow;
    char sizeHigh;
    char sizeLow;
    short version;
    if (!chunk) {
        xacTrace(s_noStructureChunk);
        return -1;
    }
    chunk += 20;
    versionHigh = *chunk++;
    versionLow = *chunk++;
    header->m_version = versionHigh << 8 | (unsigned char)versionLow;
    sizeHigh = *chunk++;
    sizeLow = *chunk;
    header->m_size = sizeHigh << 8 | (unsigned char)sizeLow;
    header->m_offset = 24;
    version = header->m_version;
    if (version > 0 && header->m_size > 0)
        return 0;
    switch (version) {
    case 1:
        header->m_size = 68;
        break;
    case 2:
        header->m_size = 76;
        break;
    case 3:
        header->m_size = 84;
        break;
    case 4:
        header->m_size = 92;
        break;
    default:
        xacTrace(s_badStructureVersion);
        return -1;
    }
    return 0;
}
