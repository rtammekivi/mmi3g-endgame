/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CISLitIteratorC2Ev=0x08cc7440 */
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
            int size;
            const char *data;
            m_loadedBlock = m_database->loadBlock(m_blockIndex, &size, &data, &m_cursors);
            if (!m_loadedBlock)
                m_blockIndex = -1;
        }
    }
    return *this;
}
