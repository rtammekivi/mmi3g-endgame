/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c memcpy=0x08049910 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitDatabaseIterator.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

void CISLitDatabaseIterator::setBlock(void *block)
{
    if (m_loadedBlock && m_database)
        m_database->releaseBlock(m_loadedBlock);
    m_loadedBlock = block;
}

CISLitLocation CISLitDatabaseIterator::getLocation() const
{
    CISLitLocation location;
    if (m_blockIndex >= 0) {
        location.m_block = m_blockIndex;
        location.m_index = m_recordNumber;
    }
    return location;
}

int CISLitDatabaseIterator::next()
{
    if (m_blockIndex < 0)
        return 0;
    int isFound = parse();
    if (isFound)
        return 1;
    return seek(m_blockIndex + 1, 0, 0, isFound);
}

int CISLitDatabaseIterator::previous()
{
    if (m_blockIndex < 0)
        return 0;
    if (m_recordNumber > 0)
        return seek(m_blockIndex, m_recordNumber - 1, 0, 0);
    if (!seek(m_blockIndex - 1, 0, 0, 0))
        return 0;
    return seek(m_blockIndex, m_blockHeader.m_block - 1, 0, 0);
}

int CISLitDatabaseIterator::getElementAmount()
{
    if (!m_textAmount) {
        CISLitLocation location = m_textStart;
        if (position(&location, 0, 0) != 1)
            return 0;
    }
    return m_textAmount;
}

CISLitDatabaseIterator &CISLitDatabaseIterator::operator=(const CISLitDatabaseIterator &other)
{
    if (&other != this) {
        reset();
        memcpy(this, &other, CopiedSize);
        m_database = other.m_database;
        m_blockIndex = other.m_blockIndex;
        m_cursors = other.m_cursors;
        if (m_blockIndex >= 0) {
            const char *text;
            unsigned size;
            m_loadedBlock = m_database->loadBlock(m_blockIndex, &text, &size, &m_cursors);
            if (!m_loadedBlock)
                m_blockIndex = -1;
        }
    }
    return *this;
}


int CISLitCursorTable::position(CISLitIterator *iterator, int index, unsigned blockSize)
{
    if (iterator->m_recordNumber <= index && iterator->getEndRecord() > index) {
        if (iterator->hasIndex())
            iterator->rewind();
        return 1;
    }
    if (!m_amount) {
        int amount = 0;
        iterator->restart();
        CISLitRecordRange *range = m_ranges;
        int rest = RangeAmount;
        while (iterator->parse() && amount < RangeAmount) {
            int limit = iterator->m_recordAmount + (int)(blockSize - iterator->m_recordAmount) / rest;
            for (;;) {
                if (iterator->m_recordAmount > limit)
                    break;
                if (!iterator->parse())
                    break;
            }
            rest--;
            iterator->getRange(range++);
            amount++;
        }
        m_cursor = iterator->m_cursor;
        m_amount = amount;
        iterator->restart();
        if (!m_amount)
            return 1;
    }
    if (index < getFirst(0)) {
        if (iterator->hasIndex())
            iterator->rewind();
        return 1;
    }
    int low = 0;
    int high = m_amount;
    while (low + 1 < high) {
        int middle = (low + high) >> 1;
        if (getFirst(middle) > index)
            high = middle;
        else
            low = middle;
    }
    if (iterator->m_recordNumber <= index && iterator->m_recordNumber >= getFirst(low)) {
        if (iterator->hasIndex()) {
            if (iterator->getEndRecord() >= index)
                iterator->rewind();
        }
        return 1;
    }
    return iterator->restoreRange(&m_ranges[low]);
}
