/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacEndian.h"
#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_poiSource[] __asm__("s_09438250");
#define XAC_SOURCE_FILE s_poiSource
#define XAC_LINK_LIMIT 256

extern char g_linksLock[] __asm__("d_09438940");
extern const char s_linksLocked[] __asm__("s_09438408");
extern const char s_linksTooSmall[] __asm__("s_09438430");
extern const char s_linksTooMany[] __asm__("s_09438468");
extern const char s_linksChanged[] __asm__("s_094384ac");

int xacReadPoiChunk(unsigned poi, int parts, SXacPoiTables *tables) __asm__("FUN_08278cac");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacGetPoiLinks(unsigned poi, unsigned *links, int size) __asm__("FUN_08284240");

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

static inline int xacIsPoiVersion(unsigned short version)
{
    if (version != 5 && version != 7 && version != 8)
        if (version != 9)
            return 0;
    return 1;
}

static inline short readLinks(unsigned kind, int index, SXacPoiTables *tables, unsigned *links, int size)
{
    short count;
    int position;

    count = tables ? 0 : -1;
    XAC_ASSERT(links, 2080);
    XAC_ASSERT((tables->m_type & 0xc0000000) == 0xc0000000, 2082);
    if (tables == 0)
        goto failed;
    if (!links)
        goto failed;
    if (index < 0)
        goto failed;
    if (index >= tables->m_index.m_count)
        goto failed;
    if (tables->m_version > 6) {
        const unsigned char *offset = (const unsigned char *)tables->m_streets.m_data + (index >> 4) * 3;
        const unsigned char *in = (const unsigned char *)tables->m_places.m_data;
        int last;
        short i;

        in += offset[0] << 16;
        in += offset[1] << 8;
        in += offset[2];
        last = (tables->m_index.m_count - 1) & ~15;
        count = index < last ? 16 : tables->m_index.m_count - last;
        position = index & 15;
        if (position >= count)
            goto failed;
        if (tables->m_version > 8) {
            unsigned short place;
            unsigned short low;

            in += count;
            for (i = 0; i < position; i++) {
                unsigned char flags = *in++;
                unsigned char more = *in++;
                in += 4;
                in += flags & 3;
                in += flags >> 2 & 3;
                in += flags >> 4 & 1;
                in += flags >> 7 & 1;
                in += more & 3;
                if (xacHasPart(more, 6))
                    in += in[0] << 8 | in[1];
                in += 2;
                in += more >> 2 & 3;
                in += more >> 4 & 3;
                if (more & 0x80)
                    in += in[0] << 8 | in[1];
            }
            unsigned char flags = *in++;
            unsigned char more = *in++;
            in += 4;
            in += flags & 3;
            in += flags >> 2 & 3;
            in += flags >> 4 & 1;
            in += flags >> 7 & 1;
            in += more & 3;
            if (xacHasPart(more, 6))
                in += in[0] << 8 | in[1];
            XAC_READ_PACKED(place, in, more >> 2 & 3);
            XAC_READ_PACKED(low, in, more >> 4 & 3);
            count = 1;
            if (size < count) {
                xacTrace(s_linksTooSmall, index);
                goto failed;
            }
            links[count - 1] = place << 16 | (low & 0x7ffe);
            if (kind <= 1)
                links[count - 1] += tables->m_firstLetters << 16;
            if (more & 0x80) {
                in += 3;
                position = *in++;
                unsigned char bits = 0;
                for (i = 0; i < position; i++) {
                    if (!(i & 1))
                        bits = *in++;
                    XAC_READ_PACKED(place, in, bits & 3);
                    bits >>= 2;
                    XAC_READ_PACKED(low, in, bits & 3);
                    bits >>= 2;
                    count++;
                    if (size < count)
                        goto full;
                    links[count - 1] = place << 16 | (low & 0x7ffe);
                    if (kind <= 1)
                        links[count - 1] += tables->m_firstLetters << 16;
                }
            }
        } else {
            unsigned short place;
            unsigned short low;

            for (i = 0; i < position; i++) {
                unsigned char flags = *in++;
                unsigned char more = *in++;
                in += 6;
                in -= more >> 5 & 1;
                in += flags & 3;
                flags >>= 2;
                in += flags & 3;
                flags >>= 2;
                in += flags & 1;
                in += more >> 3 & 3;
                in += 2;
                in += more & 1;
                more >>= 1;
                in += more & 1;
                more >>= 1;
                if (more & 1)
                    in += in[0] << 8 | in[1];
            }
            unsigned char flags = *in++;
            unsigned char more = *in++;
            in += 6;
            in -= more >> 5 & 1;
            in += flags & 3;
            flags >>= 2;
            in += flags & 3;
            flags >>= 2;
            in += flags & 1;
            in += more >> 3 & 3;
            XAC_READ_PACKED(place, in, more & 1);
            XAC_READ_PACKED(low, in, more >> 1 & 1);
            count = 1;
            if (size < count) {
                xacTrace(s_linksTooSmall, index);
                goto failed;
            }
            links[count - 1] = place << 16 | (low & 0x7ffe);
            if (kind <= 1)
                links[count - 1] += tables->m_firstLetters << 16;
            if (more >> 2 & 1) {
                in += 3;
                position = *in++;
                unsigned char bits = 0;
                for (i = 0; i < position; i++) {
                    if ((i & 3) == 0)
                        bits = *in++;
                    XAC_READ_PACKED(place, in, bits & 1);
                    bits >>= 1;
                    XAC_READ_PACKED(low, in, bits & 1);
                    bits >>= 1;
                    count++;
                    if (size < count)
                        goto full;
                    links[count - 1] = place << 16 | (low & 0x7ffe);
                    if (kind <= 1)
                        links[count - 1] += tables->m_firstLetters << 16;
                }
            }
        }
    } else if (tables->m_version == 5) {
        const char *data = tables->m_places.m_data + index * 20;

        if (size <= 0) {
            xacTrace(s_linksTooSmall, index);
            goto failed;
        }
        data++;
        const char *in = data;
        if (*in++ & 0x80) {
            int offset = xacReadLong(in);
            int linkCount = (unsigned char)tables->m_parts80.m_data[offset + 1];
            if (linkCount > XAC_LINK_LIMIT) {
                linkCount = XAC_LINK_LIMIT;
                xacTrace(s_linksTooMany, index);
            }
            short i;
            offset += 2;
            for (i = 0; i < linkCount; i++) {
                if (i >= size)
                    goto full;
                links[i] = xacReadLong(tables->m_parts80.m_data + offset);
                if (kind <= 1)
                    links[i] += tables->m_firstLetters << 16;
                offset += 4;
            }
        } else {
            links[0] = xacReadLong(in);
            if (kind <= 1)
                links[0] += tables->m_firstLetters << 16;
        }
    } else {
        goto failed;
    }
    return 0;
full:
    return 1;
failed:
    return -1;
}

int xacGetPoiLinks(unsigned poi, unsigned *links, int size)
{
    SXacPoiTables tables;
    int mark;

    XAC_ASSERT(links, 1512);
    xacLock(g_linksLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_linksLocked);
        goto failed;
    }
    if ((poi & 0xc0000000) != 0xc0000000)
        goto failed;
    if (!links)
        goto failed;
    if (xacReadPoiChunk(poi, 16, &tables))
        goto failed;
    if (!xacIsPoiVersion(tables.m_version))
        goto failed;
    if (readLinks((poi & 0x30000000) >> 28, xacNameIndex(poi), &tables, links, size))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_linksChanged);
        goto failed;
    }
    xacUnlock(g_linksLock, 1543);
    return 0;
failed:
    xacUnlock(g_linksLock, 1548);
    return -1;
}
