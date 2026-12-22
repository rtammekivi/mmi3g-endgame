/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: atoi=0x0804c9d8 */
#include "CISLitCodeTable.h"

extern "C" int atoi(const char *text);

static inline int isBefore(const char *data, const char *end) { return data < end; }

static inline int isUnset(CISLitLocation location) { return location.m_block < 0; }

static inline int openFirstTable(CISLitDatabaseIterator *iterator, int recordAmount)
{
    if (recordAmount <= 0 || isUnset(iterator->m_city))
        return 0;
    CISLitLocation location = iterator->m_city;
    return iterator->position(&location, 0, 0);
}

const char *CISLitCodeTable::findTable(int country, int table, unsigned code, int *amount, unsigned *first, unsigned *last)
{
    CISLitDatabaseIterator *iterator = &m_iterator;
    if (iterator->m_recordType != CISLitIterator::RecordTree || (int)iterator->m_poiAmount <= 6)
        return 0;
    if (iterator->m_firstTile != m_kind && !(iterator->m_firstTile == KindLarge && m_kind == KindSmall))
        return 0;
    const char *data = iterator->m_blockHeader.m_text;
    data += (unsigned short)iterator->m_flagsPoi;
    if (readShort(data) != country)
        return 0;
    data += 2;
    if (readShort(data) != table)
        return 0;
    data += 2;
    *amount = readShort(data);
    data += 2;
    if (iterator->m_firstTile == KindLarge) {
        unsigned value = readShort(data);
        data += 2;
        value = (value << 8) + (unsigned char)*data++;
        value = (value << 8) + (unsigned char)*data++;
        *first = value;
        value = readShort(data);
        data += 2;
        value = (value << 8) + (unsigned char)*data++;
        value = (value << 8) + (unsigned char)*data++;
        *last = value;
        if (code && (code < *first || code > *last))
            return 0;
    } else {
        *first = 0;
        *last = 0xffffffff;
    }
    return data;
}

int CISLitCodeTable::convert(int country, int table, char *text)
{
    if (!text)
        return 0;
    int code = atoi(text);
    if (code <= 0)
        return 0;
    CISLitDatabaseIterator *iterator = &m_iterator;
    if (!iterator->seek(0, 0, 0, 0) || iterator->m_recordType != 1)
        return 0;
    do {
        if (!iterator->parseNext(0, 0))
            break;
    } while (iterator->m_elementIndex != country);
    int recordAmount = iterator->getNameLength();
    if (!openFirstTable(iterator, recordAmount))
        return 0;
    while (recordAmount > 0) {
        int amount;
        unsigned first;
        unsigned last;
        const char *data = findTable(country, table, code, &amount, &first, &last);
        if (data) {
            const char *end = getRecord() + m_iterator.m_poiAmount;
            while (amount > 0 && data + SmallestEntry < end) {
                int value = readShort(data);
                data += 2;
                if (m_iterator.m_firstTile == KindLarge) {
                    value = (value << 16) + ((unsigned char)data[0] << 8) + (unsigned char)data[1];
                    data += 2;
                }
                int size = readShort(data);
                data += 2;
                if (value == code) {
                    formatEntry(data, text);
                    return 1;
                }
                data += size;
                amount--;
            }
        }
        recordAmount--;
        if (recordAmount > 0 && !m_iterator.next())
            break;
    }
    return 0;
}

int CISLitCodeTable::getText(int country, int table, int code, int size, char *text)
{
    if (isMissing(text) | isAtMost(size, 1))
        return 0;
    CISLitDatabaseIterator *iterator = &m_iterator;
    if (!iterator->seek(0, 0, 0, 0) || iterator->m_recordType != 1)
        return 0;
    int recordAmount = iterator->getNameLength();
    if (!openFirstTable(iterator, recordAmount))
        return 0;
    while (recordAmount > 0) {
        int amount;
        unsigned first;
        unsigned last;
        const char *data = findTable(country, table, code, &amount, &first, &last);
        if (data) {
            const char *end = getRecord() + m_iterator.m_poiAmount;
            while (amount > 0 && data + SmallestEntry < end) {
                int value = readShort(data);
                data += 2;
                if (m_iterator.m_firstTile == KindLarge) {
                    value = (value << 16) + ((unsigned char)data[0] << 8) + (unsigned char)data[1];
                    data += 2;
                }
                int entrySize = readShort(data);
                data += 2;
                if (value == code) {
                    format(data, size, text);
                    return 1;
                }
                data += entrySize;
                amount--;
            }
        }
        recordAmount--;
        if (recordAmount > 0 && !m_iterator.next())
            break;
    }
    return 0;
}
