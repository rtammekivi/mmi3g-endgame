/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-cse-skip-blocks */

#include "xacEndian.h"
#include "xacNameTables.h"

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacGetAreaChunkCount(void) __asm__("FUN_0827e53c");
int xacFillAreaTables(char *data, int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827e678");

int xacFillAreaTables(char *data, int chunk, unsigned parts, SXacNameTables *info)
{
    if (!data)
        return -1;
    if (!info)
        return -1;
    if (chunk < 0 || chunk >= xacGetAreaChunkCount())
        return -1;
    info->m_type = 0;
    info->m_chunk = chunk;
    info->m_part = 0;
    info->m_version = XAC_SHORT(data + 20);
    if (xacHasPart(parts, 0)) {
        info->m_names.m_count = xacReadLong(data + 24);
        info->m_names.m_offset = xacReadLong(data + 28);
        info->m_tokens.m_count = xacReadLong(data + 36);
        info->m_tokens.m_offset = xacReadLong(data + 40);
        info->m_layers.m_count = xacReadLong(data + 48);
        info->m_layers.m_offset = xacReadLong(data + 52);
        info->m_index.m_count = xacReadLong(data + 60);
        info->m_index.m_offset = xacReadLong(data + 64);
        if (info->m_version <= 2) {
            info->m_letters.m_count = 0;
            info->m_letters.m_offset = 0;
        } else {
            info->m_letters.m_count = xacReadLong(data + 92);
            info->m_letters.m_offset = xacReadLong(data + 96);
        }
    }
    if (xacHasPart(parts, 3)) {
        info->m_numbers.m_count = xacReadLong(data + 72);
        info->m_numbers.m_offset = xacReadLong(data + 76);
    }
    if (xacHasPart(parts, 2)) {
        info->m_groups.m_offset = xacReadLong(data + 84);
        info->m_groups.m_count = xacReadLong(data + 88);
    }
    info->m_names.m_data = data + info->m_names.m_offset;
    info->m_tokens.m_data = data + info->m_tokens.m_offset;
    info->m_layers.m_data = data + info->m_layers.m_offset;
    info->m_index.m_data = data + info->m_index.m_offset;
    if (info->m_version <= 2)
        info->m_letters.m_data = 0;
    else
        info->m_letters.m_data = data + info->m_letters.m_offset;
    info->m_numbers.m_data = data + info->m_numbers.m_offset;
    info->m_groups.m_data = data + info->m_groups.m_offset;
    return 0;
}
