/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 memcpy=0x08049910 */
#include "CLitCharacterStatistics.h"

static inline int isNullLocation(const CISLitLocation &location)
{
    return location.m_block < 0;
}

static inline int positionAt(CISLitDatabaseIterator *iterator, CISLitLocation location)
{
    return iterator->position(&location, 0, 0);
}

static inline int openCity(CISLitDatabaseIterator *const &iterator)
{
    CISLitLocation root(0, 0);
    if (!iterator->position(&root, 0, 0))
        return 0;
    if (iterator->m_recordType != 1)
        return 0;
    CISLitLocation city = iterator->getCity();
    if (isNullLocation(city))
        return 0;
    return positionAt(iterator, city);
}

int CLitCharacterStatistics::open(const CISLitLocation *location, int isReversed, int column)
{
    if (isNullLocation(m_first)) {
        if (!openCity(m_iterator))
            return 0;
        m_location.reset();
        m_table.reset();
        while (m_iterator->m_recordType == CISLitIterator::RecordTree) {
            if (m_iterator->m_firstTile >= FirstTable) {
                if (m_iterator->m_firstTile <= LastTable)
                    break;
            }
            if (!m_iterator->next())
                return 0;
        }
        if (m_iterator->m_recordType != CISLitIterator::RecordTree)
            return 0;
        m_first = m_iterator->getLocation();
    }

    int block = location->m_block;
    int index = (unsigned short)location->m_index;
    int lowBlock = (unsigned short)block;
    int highIndex = index ^ ((block >> 3) & 0xe000);
    if (isNullLocation(*location)) {
        highIndex = 0;
        lowBlock = 0;
    }

    if (isNullLocation(m_table) || m_location.m_block != block || (unsigned short)m_location.m_index != index) {
        m_table.reset();
        m_location = *location;
        while (m_iterator->m_recordType == CISLitIterator::RecordTree) {
            if (m_iterator->m_firstTile < FirstTable)
                break;
            if (m_iterator->m_firstTile >= LastTable)
                break;
            const unsigned char *table = reinterpret_cast<const unsigned char *>(m_iterator->m_blockHeader.m_text);
            table += (unsigned short)m_iterator->m_flagsPoi;
            if (table && readShort(table) == lowBlock && readShort(table + 2) == highIndex) {
                m_table = m_iterator->getLocation();
                break;
            }
            if (!m_iterator->next())
                break;
        }
        if (m_table.m_block < 0)
            return 0;
    }

    int target = isReversed ? FirstTable + ReversedOffset + column : FirstTable + column;
    while (m_iterator->m_recordType == CISLitIterator::RecordTree) {
        if (m_iterator->m_firstTile == target) {
            const unsigned char *table = reinterpret_cast<const unsigned char *>(m_iterator->m_blockHeader.m_text);
            table += (unsigned short)m_iterator->m_flagsPoi;
            if (table && readShort(table) == lowBlock && readShort(table + 2) == highIndex)
                return 1;
        }
        if (!m_iterator->next())
            break;
    }
    return 0;
}

int CLitCharacterStatistics::getAmount() const
{
    const CISLitDatabaseIterator *iterator = m_iterator;
    const char *text = iterator->m_blockHeader.m_text;
    const unsigned char *table = reinterpret_cast<const unsigned char *>(text + (unsigned short)iterator->m_flagsPoi);
    if (iterator->m_recordType == CISLitIterator::RecordTree) {
        if (table && (int)iterator->m_poiAmount >= HeaderSize)
            return readShort(table + 4);
    }
    return 0;
}

int CLitCharacterStatistics::getCharacter(int index, unsigned short *character, int *count) const
{
    const unsigned char *table = reinterpret_cast<const unsigned char *>(m_iterator->m_blockHeader.m_text);
    table += (unsigned short)m_iterator->m_flagsPoi;
    if (m_iterator->m_recordType == CISLitIterator::RecordTree) {
        if (table && getSize() >= index * EntrySize + HeaderSize + EntrySize) {
            int offset = index * EntrySize + HeaderSize;
            *character = (table[offset] << 8) + table[offset + 1];
            *count = (((((table[offset + 2] << 8) + table[offset + 3]) << 8) + table[offset + 4]) << 8) + table[offset + 5];
            return 1;
        }
    }
    *character = 0;
    *count = 0;
    return 0;
}
