/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_skipFailed[] __asm__("s_094387a4");

const unsigned char *xacSkipName(const char *tokens, const unsigned char *data) __asm__("FUN_08278fc8");
const unsigned char *xacSkipPoiDetails(SXacPoiTables *info, const unsigned char *entry,
                                       const unsigned char *data) __asm__("FUN_082855e8");

static inline int xacIsBehind(unsigned index, unsigned count)
{
    return index >= count;
}

const unsigned char *xacSkipPoiDetails(SXacPoiTables *info, const unsigned char *entry, const unsigned char *data)
{
    unsigned short i;
    unsigned short mask;
    if (!info)
        return 0;
    if (!entry)
        return 0;
    if (!data)
        return 0;
    if (info->m_version <= 6)
        return data;
    for (i = 0, mask = 1; !xacIsBehind(i, info->m_placeCount); i++, mask <<= 1) {
        if (*entry & mask) {
            data = xacSkipName(info->m_layers.m_data, data);
            if (!data) {
                xacTrace(s_skipFailed);
                return 0;
            }
        }
    }
    return data;
}
