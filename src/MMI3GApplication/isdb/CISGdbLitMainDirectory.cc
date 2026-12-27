/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN25CISGdbLitDirectoryPointerC1Ev=0x08cc4e6c _ZN25CISGdbLitDirectoryPointerC1ER22CHeapObjectBasePointer=0x08cc7184 _ZN25CISGdbLitDirectoryPointerC1ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc7190 _ZN29CISGdbLitMainDirectoryPointerC1ERKS_=0x08cc4e1c _ZN22CISGdbLitMainDirectoryD1Ev=0x08cc5684 _ZN22CISGdbLitMainDirectoryD0Ev=0x08cc5708 _ZTV22CISGdbLitMainDirectory=0x09827238 _ZThn28_N22CISGdbLitMainDirectory9lockBlockEiPPKcPiPP17CISLitCursorTable=0x08cc5f88 _ZThn28_N22CISGdbLitMainDirectory11unlockBlockEi=0x08cc6098 _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN15CISGdbLitTablesC1Ev=0x08cc4e28 _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN22CISGdbLitMainDirectoryC1EisiijP10CGdbLoaderP13CHeapJobQueue=0x08cc4e78 */
#include "CISGdbLitMainDirectory.h"
#include "CGnTrace.h"

extern const void *const litAttributeTables[] __asm__("d_09a5a704");

extern const CGnTraceContext traceRecovery __asm__("d_098275b0");
extern const CGnTraceContext traceGetLitBlock __asm__("d_098275bc");
extern const CGnTraceContext traceGetBlockInfo __asm__("d_098275c8");
extern const CGnTraceContext traceUnLock __asm__("d_098275e0");
extern const char s_startRecoveryOfLITMainDirectory[] __asm__("s_098273c4");
extern const char s_insufficientSizeForBlocks[] __asm__("s_098273fc");
extern const char s_recoveredLITSubDirectories[] __asm__("s_0982741c");
extern const char s_blocknr0BlocknrMNumberOfLitBlocks[] __asm__("s_09827464");
extern const char s_invalidLitBlock[] __asm__("s_09827384");
extern const char s_dirIndexGetNumberOfDirectories[] __asm__("s_09827494");
extern const char s_blkPtr[] __asm__("s_09827550");

inline void *operator new(unsigned, void *memory)
{
    return memory;
}

CISGdbLitDirectoryPointer::CISGdbLitDirectoryPointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer)
{
}

CISGdbLitDirectoryPointer::CISGdbLitDirectoryPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader,
                                                     CHeapJobQueue *queue, int context)
    : CHeapObjectPointer(pointer, loader, queue, context)
{
}

CISGdbLitMainDirectoryPointer::CISGdbLitMainDirectoryPointer(const CISGdbLitMainDirectoryPointer &other)
    : CHeapObjectPointer(other)
{
}

CISGdbLitMainDirectory::~CISGdbLitMainDirectory()
{
    int directory = 1;
    int directoryAmount = getNumberOfDirectories();
    while (directory < directoryAmount) {
        m_directories[directory].~CHeapObjectBasePointer();
        directory++;
    }
}

int CISGdbLitMainDirectory::recover(int addressDifference)
{
    CGnTraceScope trace(&traceRecovery);
    GN_TRACE(&traceRecovery, GnStatus, (s_startRecoveryOfLITMainDirectory, this, m_size));
    int directoryAmount = getNumberOfDirectories();
    unsigned size = m_size;
    if (size < directoryAmount * sizeof(CHeapObjectBasePointer) + sizeof(CISGdbLitMainDirectory)) {
        GN_TRACE(&traceRecovery, GnStatus, (s_insufficientSizeForBlocks, m_numberOfLitBlocks));
        return 0;
    }
    for (int directory = 0; directory < directoryAmount; directory++) {
        if (!m_directories[directory].recover(addressDifference))
            return 0;
    }
    int recovered = 0;
    for (int directory = 0; directory < directoryAmount; directory++) {
        CISGdbLitDirectory *litDirectory = (CISGdbLitDirectory *)m_directories[directory].m_object;
        if (litDirectory) {
            if (!litDirectory->recover(addressDifference))
                return 0;
            recovered++;
        }
    }
    GN_TRACE(&traceRecovery, GnStatus, (s_recoveredLITSubDirectories, recovered));
    m_time = getHeapTime();
    return 1;
}

CISGdbLitDirectoryPointer CISGdbLitMainDirectory::getDirectory(int directoryIndex, int loadAndWait)
{
    if (directoryIndex < 0 || directoryIndex * BlocksPerDirectory >= m_numberOfLitBlocks)
        return CISGdbLitDirectoryPointer();
    if (loadAndWait) {
        CISGdbLitDirectoryPointer directory(m_directories[directoryIndex], this, m_jobQueue, directoryIndex);
        return directory;
    }
    CISGdbLitDirectoryPointer directory(m_directories[directoryIndex]);
    return directory;
}

CISGdbLitBlockPointer CISGdbLitMainDirectory::getLitBlock(int blockNumber, int loadAndWait)
{
    CGnTraceScope trace(&traceGetLitBlock);
    CISGdbLitBlockPointer block;
    if (!(blockNumber >= 0 && blockNumber < m_numberOfLitBlocks))
        GN_ASSERT(&traceGetLitBlock, GnError, 467, s_blocknr0BlocknrMNumberOfLitBlocks, (s_invalidLitBlock));
    if (blockNumber >= 0 && blockNumber < m_numberOfLitBlocks) {
        int directoryIndex = blockNumber >> 8;
        if (!(directoryIndex < getNumberOfDirectories()))
            GN_ASSERT(&traceGetLitBlock, GnError, 471, s_dirIndexGetNumberOfDirectories, (s_invalidLitBlock));
        if (directoryIndex < getNumberOfDirectories()) {
            CISGdbLitDirectoryPointer directory = getDirectory(directoryIndex, loadAndWait);
            if (directory.isValid())
                block = directory->getLitBlock(blockNumber & 0xff, loadAndWait);
        }
    }
    return block;
}

void CISGdbLitMainDirectory::getBlockInfo(int blockNumber, int *isLoaded, int *size)
{
    CGnTraceScope trace(&traceGetBlockInfo);
    *isLoaded = 0;
    *size = 0;
    if (!(blockNumber >= 0 && blockNumber < m_numberOfLitBlocks))
        GN_ASSERT(&traceGetBlockInfo, GnError, 494, s_blocknr0BlocknrMNumberOfLitBlocks, (s_invalidLitBlock));
    if (blockNumber >= 0 && blockNumber < m_numberOfLitBlocks) {
        int directoryIndex = blockNumber >> 8;
        if (!(directoryIndex < getNumberOfDirectories()))
            GN_ASSERT(&traceGetBlockInfo, GnError, 498, s_dirIndexGetNumberOfDirectories, (s_invalidLitBlock));
        if (directoryIndex < getNumberOfDirectories()) {
            CISGdbLitDirectoryPointer directory = getDirectory(directoryIndex, 0);
            if (directory.isValid()) {
                CISGdbLitBlockPointer block = directory->getLitBlock(blockNumber & 0xff, 0);
                if (block.isValid()) {
                    *isLoaded = 1;
                    *size = block->m_size;
                } else {
                    unsigned long long offset = 0;
                    directory->getDataBlock(blockNumber & 0xff, &offset, size);
                }
            }
        }
    }
}

void CISGdbLitMainDirectory::getDirectoryRange(int directoryIndex, int *offset, int *size, int *blockAmount)
{
    directoryIndex *= BlocksPerDirectory;
    *blockAmount = BlocksPerDirectory;
    if (directoryIndex + BlocksPerDirectory > m_numberOfLitBlocks)
        *blockAmount = m_numberOfLitBlocks - directoryIndex;
    *offset = m_offset + m_entrySize * directoryIndex;
    *size = m_entrySize * *blockAmount;
}

void CISGdbLitMainDirectory::freeAll()
{
    int directoryAmount = getNumberOfDirectories();
    for (int index = 0; index < directoryAmount; index++) {
        CISGdbLitDirectoryPointer directory = getDirectory(index, 0);
        if (directory.isValid())
            directory->freeAll();
        m_directories[index].reset();
    }
}

int CISGdbLitMainDirectory::lockBlock(int blockNumber, const char **data, int *size, CISLitCursorTable **cursors)
{
    CISGdbLitBlockPointer block = getLitBlock(blockNumber, 1);
    if (block.isValid()) {
        block->addReference();
        *data = block->m_data;
        *size = block->m_dataSize;
        *cursors = block->getCursors();
        if ((unsigned)m_lockedBlockAmount < LockedBlockAmount) {
            int first = 0;
            int last = m_lockedBlockAmount;
            while (first + 1 < last) {
                int middle = (first + last) / 2;
                if (m_lockedBlocks[middle] > blockNumber)
                    last = middle;
                else
                    first = middle;
            }
            if (!(first < m_lockedBlockAmount && m_lockedBlocks[first] == blockNumber)) {
                for (int index = m_lockedBlockAmount; index > last; index--)
                    m_lockedBlocks[index] = m_lockedBlocks[index - 1];
                m_lockedBlocks[last] = blockNumber;
                m_lockedBlockAmount++;
            }
        }
        return blockNumber + 1;
    }
    *data = 0;
    *size = 0;
    *cursors = 0;
    return 0;
}

void CISGdbLitMainDirectory::unlockBlock(int lockId)
{
    CGnTraceScope trace(&traceUnLock);
    CISGdbLitBlockPointer block = getLitBlock(lockId - 1, 1);
    if (!block.isValid())
        GN_ASSERT(&traceUnLock, GnError, 699, s_blkPtr, (s_invalidLitBlock));
    if (block.isValid())
        block->release();
}

CISGdbLitMainDirectory::CISGdbLitMainDirectory(int blockAmount, short entrySize, int offset, int, unsigned type, CGdbLoader *loader, CHeapJobQueue *jobQueue)
    : CHeapObject(16, 0), m_loader(loader), m_jobQueue(jobQueue)
{
    m_numberOfLitBlocks = blockAmount;
    m_entrySize = entrySize;
    m_skippedSize = 0;
    m_offsetFormat = 4;
    m_compressedSizeFormat = 4;
    m_sizeFormat = 0;
    m_flagsFormat = 0;
    m_offset = offset;
    m_lockedBlockAmount = -1;
    m_lockedBlocks[0] = -1;
    m_tables.m_blockAmount = blockAmount;
    m_tables.m_type = type;
    if (type <= 11) m_tables.m_attributes = litAttributeTables[type];
    int directoryAmount = getNumberOfDirectories();
    for (int directory = 1; directory < directoryAmount; directory++)
        new (&m_directories[directory]) CHeapObjectBasePointer;
}
