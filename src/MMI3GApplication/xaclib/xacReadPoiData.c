/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_poiSource[] __asm__("s_09438250");
#define XAC_SOURCE_FILE s_poiSource
#define XAC_NO_NAME 0x3ffff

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
int xacReadPoiData(unsigned kind, int index, SXacPoiTables *tables, SXacPoiRecord *record, const unsigned char *data,
                   unsigned short *block) __asm__("FUN_082849b8");
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
unsigned xacNameId(int place, int layer, int index) __asm__("FUN_082828dc");
int xacGetBlockChunk(unsigned short block) __asm__("FUN_08ea44f4");

#define XAC_READ_PACKED(value, data, bytes) \
    do { \
        int byte; \
        value = *data++; \
        if (xacHasPart(value, 7)) \
            value |= 0xffffff00; \
        for (byte = 1; byte <= (bytes); byte++) { \
            value <<= 8; \
            value |= *data++; \
        } \
    } while (0)

int xacReadPoiData(unsigned kind, int index, SXacPoiTables *tables, SXacPoiRecord *record, const unsigned char *data,
                   unsigned short *block)
{
    unsigned short place;
    unsigned short version;

    if (!tables) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1878);
        return -1;
    }
    if (!record) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1881);
        return -1;
    }
    if (!data) {
        if (xacReadPoiRecord(index, tables, record, &data)) {
        failed:
            return -1;
        }
    } else {
        XAC_ASSERT((tables->m_type & 0xc0000000) == 0xc0000000, 1896);
        if ((tables->m_type & 0xc0000000) != 0xc0000000)
            goto failed;
        if (index < 0)
            goto failed;
        if (index >= tables->m_index.m_count)
            goto failed;
    }
    version = tables->m_version;
    if (version > 6) {
        const char *origin;
        const unsigned char *in = data;
        int chunk;
        unsigned char flags = *in++;
        unsigned char more = *in++;

        if (version > 8) {
            const unsigned char *offset = (const unsigned char *)tables->m_streets.m_data + (index >> 4) * 3;
            const unsigned char *types = (const unsigned char *)tables->m_places.m_data;
            unsigned short links;
            unsigned link;
            int last;
            short count;

            types += offset[0] << 16;
            types += offset[1] << 8;
            types += offset[2];
            last = (tables->m_index.m_count - 1) & ~15;
            count = index < last ? 16 : tables->m_index.m_count - last;
            if ((index & 15) >= count)
                goto failed;
            record->m_type = types[index & 15];
            record->m_chunk = tables->m_chunk;
            XAC_READ_PACKED(record->m_x, in, flags & 3);
            XAC_READ_PACKED(record->m_y, in, flags >> 2 & 3);
            record->m_flags = 0;
            XAC_READ_PACKED(record->m_tile, in, flags >> 4 & 1);
            if (flags & 0x80)
                record->m_group = *in++;
            else
                record->m_group = tables->m_detailCount;
            XAC_READ_PACKED(record->m_name, in, more & 3);
            if (xacHasPart(more, 6))
                in += in[0] << 8 | in[1];
            XAC_READ_PACKED(place, in, more >> 2 & 3);
            XAC_READ_PACKED(links, in, more >> 4 & 3);
            link = place << 16 | (links & 0x7ffe);
            if (kind <= 1)
                link += tables->m_firstLetters << 16;
            if (link & 0x7ffe)
                record->m_count = 1;
            else
                record->m_count = 0;
            if (more & 0x80) {
                record->m_count += in[3];
            }
            origin = tables->m_details.m_data + (flags >> 5 & 3) * 10;
        } else {
            const unsigned char *extra;

            record->m_type = *in++;
            record->m_chunk = tables->m_chunk;
            if (xacHasPart(more, 5))
                record->m_group = tables->m_detailCount;
            else
                record->m_group = *in++;
            XAC_READ_PACKED(record->m_x, in, flags & 3);
            XAC_READ_PACKED(record->m_y, in, flags >> 2 & 3);
            record->m_flags = 0;
            XAC_READ_PACKED(record->m_tile, in, flags >> 4 & 1);
            XAC_READ_PACKED(record->m_name, in, more >> 3 & 3);
            XAC_READ_PACKED(place, in, more & 1);
            more >>= 1;
            extra = in + (more & 1);
            more >>= 1;
            record->m_count = 1;
            if (more & 1)
                record->m_count = extra[4] + 1;
            origin = tables->m_details.m_data;
            origin += (flags >> 5 & 3) * 10;
        }
        if (kind <= 1)
            chunk = tables->m_chunk;
        else
            chunk = xacGetBlockChunk(place);
        record->m_name = xacNameId(0x80000000, chunk, xacNameIndex(record->m_name));
        record->m_placeCount = tables->m_placeCount;
        record->m_x += xacReadLong(origin);
        record->m_y += xacReadLong(origin + 4);
        origin += 8;
        record->m_tile += XAC_SHORT(origin);
    } else if (version == 5) {
        const char *start = (const char *)data;
        const char *flags;

        record->m_type = (unsigned char)*start;
        flags = start + 1;
        record->m_chunk = tables->m_chunk;
        record->m_group = *flags & 127;
        const char *link = start + 2;
        place = XAC_SHORT(link);
        record->m_x = xacReadLong(start + 6);
        record->m_y = xacReadLong(start + 10);
        start += 14;
        record->m_flags = 0;
        short high = *start++;
        record->m_tile = high << 8 | (unsigned char)*start++;
        record->m_name = xacReadLong(start);
        if (kind == 1)
            record->m_name = XAC_NO_NAME;
        else if (kind == 0)
            record->m_name = xacNameId(0x80000000, tables->m_chunk, xacNameIndex(record->m_name));
        record->m_placeCount = tables->m_placeCount;
        record->m_count = 1;
        if (*flags & 0x80)
            record->m_count = tables->m_parts80.m_data[xacReadLong(link) + 1];
    } else {
        return -1;
    }
    if (block)
        *block = place;
    return 0;
}
