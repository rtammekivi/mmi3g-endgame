/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

extern const char s_poiSource[] __asm__("s_09438250");
#define XAC_SOURCE_FILE s_poiSource

typedef struct {
    short m_first;
    char m_pad2[10];
    int m_offset;
    char m_pad16[244 - 16];
} SXacPoiPart;

typedef struct {
    SXacPoiPart m_parts[16];
    char m_pad[2];
    short m_count;
} SXacPoiParts;

int xacSearchPart(int poi, int first, int key, int offset, int size, int a, int b) __asm__("FUN_082833d8");
int xacSearchParts(SXacPoiParts *parts, int poi, int key, int size, int a, int b) __asm__("FUN_08285680");

int xacSearchParts(SXacPoiParts *parts, int poi, int key, int size, int a, int b)
{
    int result = -1;
    int i;

    if (!parts) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 2598);
        return -1;
    }
    for (i = 0; i < parts->m_count; i = (short)(i + 1))
        if (!xacSearchPart(poi, parts->m_parts[i].m_first, key, parts->m_parts[i].m_offset, size, a, b))
            result = 0;
    return result;
}
