/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CTmcSharedMemory.h"

inline unsigned short readCode(const unsigned char *bytes)
{
    return (bytes[0] << 8) + bytes[1];
}

const int *CTmcSharedMemory::field(const CTmcRecord *record, unsigned field) const
{
    if (!m_layout)
        return 0;
    if (m_layout->m_mapOffset) {
        const unsigned char *map = (const unsigned char *)m_layout + m_layout->m_mapOffset;
        if (field >= map[0])
            return 0;
        field = map[field + 1];
    }
    if (field >= m_layout->m_fieldCount)
        return 0;
    return (const int *)((const char *)record + m_layout->m_fieldOffset) + field;
}

int CTmcSharedMemory::fieldValue(const CTmcRecord *const record, unsigned field) const
{
    if (field == 13)
        return record->m_country;
    const int *value = this->field(record, field);
    if (!value)
        return 0;
    return *value;
}

int CTmcSharedMemory::position(const CTmcRecord *const record, unsigned index, CTmcPosition &position) const
{
    if (index > 1)
        return 0;
    position.m_x = record->m_x[index];
    position.m_y = record->m_y[index];
    position.m_code = record->m_positionCode;
    return 1;
}

int CTmcSharedMemory::unmappedCodes(const CTmcRecord *record, unsigned short *codes, unsigned count) const
{
    unsigned i;
    for (i = 0; i < count & i <= 7; i++) {
        if (i & 1)
            codes[i] = record->m_unmappedCodes[i / 2] >> 19;
        else
            codes[i] = record->m_unmappedCodes[i / 2] >> 6 & 8191;
    }
    for (; i < count; i++)
        codes[i] = 0;
    return 1;
}

int CTmcSharedMemory::quantifiers(const CTmcRecord *record, unsigned count, unsigned short *codes,
                                  unsigned char *details) const
{
    unsigned n = 0;
    unsigned i;
    if (count == 0)
        return 0;
    for (i = 0; i <= 4; i++) {
        unsigned short code = readCode(&record->m_locations[i].m_high);
        if (code == 0)
            return n;
        codes[n] = code;
        details[n] = record->m_locations[i].m_details;
        n++;
        if (n >= count)
            return n;
    }
    unsigned next = record->m_extension;
    while (next) {
        const CTmcRecordExtension *extension = (const CTmcRecordExtension *)at(next);
        if (!extension)
            return n;
        const CTmcLocationCode *locations = extension->m_locations;
        for (i = 0; i < (extension->m_count & 63); i++) {
            unsigned short code = locations[i].code();
            codes[n] = code;
            details[n] = locations[i].m_details;
            if (code == 0)
                return n;
            n++;
            if (n >= count)
                return n;
        }
        next = extension->m_next;
    }
    return n;
}

int CTmcSharedMemory::readQuantifiers(unsigned offset, unsigned count, unsigned short *codes,
                                      unsigned char *details) const
{
    const CTmcRecord *record = (const CTmcRecord *)at(offset);
    if (!record)
        return -1;
    return quantifiers(record, count, codes, details);
}

unsigned CTmcSharedMemoryRange::offsetOf(const char *address) const
{
    if (!m_begin || !m_base)
        return 0;
    if (address >= m_begin && m_begin + m_size >= address)
        return address - m_base;
    return 0;
}
