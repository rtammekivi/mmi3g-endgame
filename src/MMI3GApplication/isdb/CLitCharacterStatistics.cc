/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitLocationC1Eit=0x08c9e3b0 memcpy=0x08049910 */
#include "CLitCharacterStatistics.h"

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
