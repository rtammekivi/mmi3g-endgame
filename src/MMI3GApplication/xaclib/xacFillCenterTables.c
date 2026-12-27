/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fstrict-aliasing -fno-optimize-sibling-calls -fno-cse-follow-jumps -fno-cse-skip-blocks */

#include "xacEndian.h"
#include "xacNameTables.h"

#define XAC_READ_LONG(target, source) \
    do { \
        (target) = xacReadLong(source); \
        break; \
    } while (1)

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
void xacGetLetters(int chunk, int kind, short *first, short *second) __asm__("FUN_08ea4090");
int xacFillCenterTables(char *data, char *mmi, int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827e98c");

int xacFillCenterTables(char *data, char *mmi, int chunk, unsigned parts, SXacNameTables *info)
{
    if (!info)
        return -1;
    if (chunk < 0 || chunk >= xacGetStreetChunkCount())
        return -1;
    info->m_type = 0x80000000;
    info->m_chunk = chunk;
    info->m_part = 0;
    if (data)
        info->m_version = XAC_SHORT(data + 20);
    else
        info->m_version = (int)data;
    if (xacHasPart(parts, 0)) {
        if (!data)
            return -1;
        info->m_names.m_count = xacReadLong(data + 24);
        info->m_names.m_offset = xacReadLong(data + 28);
        info->m_tokens.m_count = xacReadLong(data + 36);
        info->m_tokens.m_offset = xacReadLong(data + 40);
        info->m_layers.m_count = xacReadLong(data + 48);
        info->m_layers.m_offset = xacReadLong(data + 52);
        info->m_index.m_count = xacReadLong(data + 60);
        info->m_index.m_offset = xacReadLong(data + 64);
        if (info->m_version <= 1) {
            info->m_letters.m_count = 0;
            info->m_letters.m_offset = 0;
        } else {
            info->m_letters.m_count = xacReadLong(data + 88);
            info->m_letters.m_offset = xacReadLong(data + 92);
        }
    }
    if (xacHasPart(parts, 1)) {
        if (!data)
            return -1;
        xacGetLetters(chunk, 1, &info->m_lastLetters, &info->m_firstLetters);
        if (!info->m_firstLetters && !info->m_lastLetters)
            return -1;
        info->m_links.m_count = xacReadLong(data + 72);
        info->m_linkSize = xacReadLong(data + 76);
        info->m_links.m_offset = xacReadLong(data + 80);
    }
    if (xacHasPart(parts, 3)) {
        if (!mmi)
            return -1;
        XAC_READ_LONG(info->m_numbers.m_count, mmi + 24);
        XAC_READ_LONG(info->m_numbers.m_offset, mmi + 28);
    }
    if (xacHasPart(parts, 2)) {
        if (!mmi)
            return -1;
        XAC_READ_LONG(info->m_groups.m_offset, mmi + 36);
        XAC_READ_LONG(info->m_groups.m_count, mmi + 40);
    }
    if (data) {
        info->m_names.m_data = data + info->m_names.m_offset;
        info->m_tokens.m_data = data + info->m_tokens.m_offset;
        info->m_layers.m_data = data + info->m_layers.m_offset;
        info->m_index.m_data = data + info->m_index.m_offset;
        if (info->m_version <= 1)
            info->m_letters.m_data = 0;
        else
            info->m_letters.m_data = data + info->m_letters.m_offset;
        info->m_links.m_data = data + info->m_links.m_offset;
    }
    if (mmi) {
        info->m_numbers.m_data = mmi + info->m_numbers.m_offset;
        info->m_groups.m_data = mmi + info->m_groups.m_offset;
    }
    return 0;
}
