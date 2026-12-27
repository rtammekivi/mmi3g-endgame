/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_poiSource[] __asm__("s_09438250");
#define XAC_SOURCE_FILE s_poiSource

typedef struct {
    int m_x;
    int m_y;
    char m_flags;
    unsigned short m_tile;
    unsigned m_name;
    short m_chunk;
    short m_type;
    char m_group;
    char m_count;
    short m_placeCount;
} SXacPoiRecord;

int xacReadPoiRecord(int index, SXacPoiTables *tables, SXacPoiRecord *record,
                     const unsigned char **data) __asm__("FUN_08283580");

int xacReadPoiRecord(int index, SXacPoiTables *tables, SXacPoiRecord *record, const unsigned char **data)
{
    unsigned short version;

    if (!tables) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1707);
        return -1;
    }
    if (!record) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1710);
    failed:
        return -1;
    }
    XAC_ASSERT((tables->m_type & 0xc0000000) == 0xc0000000, 1713);
    if ((tables->m_type & 0xc0000000) != 0xc0000000)
        goto failed;
    if (index < 0)
        goto failed;
    if (index >= tables->m_index.m_count)
        goto failed;
    version = tables->m_version;
    if (version > 6) {
        const unsigned char *offset = (const unsigned char *)tables->m_streets.m_data + (index >> 4) * 3;
        int last;
        const unsigned char *types;
        short count;
        int position;
        short i;

        types = (const unsigned char *)tables->m_places.m_data;
        types += offset[0] << 16;
        types += offset[1] << 8;
        types += offset[2];
        last = (tables->m_index.m_count - 1) & ~15;
        count = index < last ? 16 : tables->m_index.m_count - last;
        position = index & 15;
        if (position >= count)
            goto failed;
        if (tables->m_version > 8) {
            record->m_type = types[position];
            if (data) {
                types += count;
                for (i = 0; i < position; i++) {
                    unsigned char flags = *types++;
                    unsigned char more = *types++;
                    types += 4;
                    types += flags & 3;
                    types += flags >> 2 & 3;
                    types += flags >> 4 & 1;
                    types += flags >> 7 & 1;
                    types += more & 3;
                    if (xacHasPart(more, 6))
                        types += types[0] << 8 | types[1];
                    types += 2;
                    types += more >> 2 & 3;
                    types += more >> 4 & 3;
                    if (more & 0x80)
                        types += types[0] << 8 | types[1];
                }
                *data = types;
            }
        } else {
            for (i = 0; i < position; i++) {
                unsigned char flags = *types++;
                unsigned char more = *types++;
                types += 6;
                types -= more >> 5 & 1;
                types += flags & 3;
                flags >>= 2;
                types += flags & 3;
                flags >>= 2;
                types += flags & 1;
                types += more >> 3 & 3;
                types += 2;
                types += more & 1;
                more >>= 1;
                types += more & 1;
                more >>= 1;
                if (more & 1)
                    types += types[0] << 8 | types[1];
            }
            if (data)
                *data = types;
            record->m_type = types[2];
        }
    } else if (version == 5) {
        const unsigned char *entry = (const unsigned char *)tables->m_places.m_data + index * 20;
        if (data)
            *data = entry;
        record->m_type = *entry;
    } else
        return -1;
    return 0;
}
