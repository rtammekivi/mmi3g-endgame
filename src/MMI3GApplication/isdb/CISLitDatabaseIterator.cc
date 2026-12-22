/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitDatabaseIterator.h"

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
