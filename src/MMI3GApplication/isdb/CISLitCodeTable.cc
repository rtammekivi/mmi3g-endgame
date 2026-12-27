/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: sprintf=0x0804bf58 atoi=0x0804c9d8 */
#include "CISLitCodeTable.h"

extern "C" int atoi(const char *text);
extern "C" int sprintf(char *text, const char *format, ...);
extern const short *const g_characterTypes __asm__("d_09a610f0");
extern const char s_hexByte[] __asm__("s_09827aa8");
extern const char s_number[] __asm__("s_09827ab0");
extern const char s_hexShort[] __asm__("s_09827ab4");
extern const char s_hexLong[] __asm__("s_09827abc");
extern const char s_noValue[] __asm__("s_09827ac4");

static inline int isMissing(const void *data) { return data == 0; }

static inline int isNone(int size) { return size <= 0; }

static inline int isDigit(char character) { return g_characterTypes[character] & 32; }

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

void CISLitCodeTable::format(const char *data, int size, char *text) const
{
    if (isMissing(text) | isNone(size))
        return;
    if (!data) {
        *text = 0;
        return;
    }
    int position = 0;
    int length = 0;
    while (m_format[position] && length + 1 < size) {
        char character = m_format[position];
        if (character == '%' && isDigit(m_format[position + 1])) {
            position++;
            int offset = 0;
            while (isDigit(m_format[position])) {
                offset = offset * 10 + m_format[position] - '0';
                position++;
            }
            int isHex = m_format[position] == 'x';
            position += isHex;
            char buffer[20];
            const char *source = buffer;
            switch (m_format[position]) {
            case 's':
                source = data + offset;
                break;
            case 'b':
                sprintf(buffer, isHex ? s_hexByte : s_number, (unsigned char)data[offset]);
                break;
            case 'w':
                sprintf(buffer, isHex ? s_hexShort : s_number, ((unsigned char)data[offset] << 8) + (unsigned char)data[offset + 1]);
                break;
            case 'l':
                sprintf(buffer, isHex ? s_hexLong : s_number,
                        ((unsigned char)data[offset] << 24) + ((unsigned char)data[offset + 1] << 16) +
                            ((unsigned char)data[offset + 2] << 8) + (unsigned char)data[offset + 3]);
                break;
            default:
                source = s_noValue;
                break;
            }
            while (length + 1 < size && *source && source != data + m_iterator.m_poiAmount)
                text[length++] = *source++;
        } else {
            text[length++] = character;
        }
        position++;
    }
    text[length] = 0;
}

static inline int isInside(const char *data, const char *end) { return data < end; }
static inline int isLess(int first, int second) { return first < second; }

int CISLitCodeTable::getCodes(int country, int table, int code, int maximum, int *codes)
{
    if (isMissing(codes) | isNone(maximum))
        return -1;
    CISLitDatabaseIterator *iterator = &m_iterator;
    if (!iterator->seek(0, 0, 0, 0) || iterator->m_recordType != 1)
        return -1;
    int recordAmount = iterator->getNameLength();
    if (recordAmount <= 0 || isUnset(iterator->m_city))
        return 0;
    CISLitLocation location = iterator->m_city;
    if (!iterator->position(&location, 0, 0) || iterator->m_recordType != 24)
        return -1;
    int found = 0;
    while (isLess(0, recordAmount) & isLess(found, maximum)) {
        int amount;
        unsigned first;
        unsigned last;
        const char *data = findTable(country, table, 0, &amount, &first, &last);
        if (data && !(first > (unsigned)code) && !((unsigned)code > last)) {
            const char *end = getRecord() + m_iterator.m_poiAmount;
            while (amount > 0 && isInside(data + SmallestEntry, end) & isLess(found, maximum)) {
                int value = readShort(data);
                data += 2;
                if (m_iterator.m_firstTile == KindLarge) {
                    value = (value << 16) + ((unsigned char)data[0] << 8) + (unsigned char)data[1];
                    data += 2;
                }
                int size = readShort(data);
                data += 2;
                if (value >= code)
                    codes[found++] = value;
                data += size;
                amount--;
            }
        }
        recordAmount--;
        if (isLess(0, recordAmount) & isLess(found, maximum) && !m_iterator.next())
            break;
    }
    return found;
}

int CISLitCodeTable::findText(CISLitLocation location, char *const text)
{
    CISLitDatabaseIterator *const iterator = &m_iterator;
    if (!iterator->seek(0, 0, 0, 0) || iterator->m_recordType != 1)
        return 0;
    int recordAmount = iterator->getNameLength();
    if (!openFirstTable(iterator, recordAmount))
        return 0;
    int first = (unsigned short)location.m_block;
    int second = (unsigned short)location.m_index ^ (location.m_block >> 3 & 0xe000);
    while (recordAmount > 0) {
        if (m_iterator.m_firstTile == m_kind && (int)m_iterator.m_poiAmount > 4) {
            const char *data = getRecord();
            if (data && readShort(data) == first && readShort(data + 2) == second) {
                formatEntry(data, text);
                return 1;
            }
        }
        recordAmount--;
        if (!m_iterator.next())
            break;
    }
    return 0;
}
