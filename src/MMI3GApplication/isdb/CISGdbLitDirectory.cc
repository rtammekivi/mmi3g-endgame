/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec sprintf=0x0804bf58 _ZN21CISGdbLitBlockPointerC1ER22CHeapObjectBasePointer=0x08cc719c _ZN21CISGdbLitBlockPointerC1ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc71a8 _ZN18CISGdbLitDirectoryC1EP22CHeapObjectBasePointeriishhhhhiP22CISGdbLitMainDirectory=0x08cc7018 _ZN18CISGdbLitDirectoryD1Ev=0x08cc6f94 _ZN18CISGdbLitDirectoryD0Ev=0x08cc6f3c _ZTV18CISGdbLitDirectory=0x098275ec _ZN11CHeapObject7isInUseEv=0x080b72d0 _ZN19CISGdbLitBlockEntryC1Ev=0x08cc6fe4 _ZN19CISGdbLitBlockEntryD1Ev=0x08cc6f18 */
#include "CISGdbLitMainDirectory.h"
#include "CGnTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceRecovery __asm__("d_098279dc");
extern const CGnTraceContext traceGetDataBlockOfLitBlock __asm__("d_098279e8");
extern const CGnTraceContext traceGetLitBlock __asm__("d_098279f4");
extern const char s_insufficientSizeForBlocks[] __asm__("s_09827704");
extern const char s_charMLitBlocksAddrDifferenceCharThis[] __asm__("s_09827724");
extern const char s_illegalBlockDirectoryPointer[] __asm__("s_0982775c");
extern const char s_blocknr0BlocknrMNumberOfLitBlocks[] __asm__("s_098277e8");
extern const char s_invalidLitBlock[] __asm__("s_098276dc");
extern const char s_blockIndex0BlockIndexMNumberOfLitBlocks[] __asm__("s_09827880");
extern const char s_vteGetOffset0VteGetCompressedSize0x10000[] __asm__("s_098278b4");
extern const char s_refTableDirectoryEntriesFromLoaded[] __asm__("s_0982799c");

inline void *operator new(unsigned, void *memory)
{
    return memory;
}

CISGdbLitBlockPointer::CISGdbLitBlockPointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer)
{
}

CISGdbLitBlockPointer::CISGdbLitBlockPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader,
                                             CHeapJobQueue *queue, int context)
    : CHeapObjectPointer(pointer, loader, queue, context)
{
}

unsigned long long CISGdbLitBlockEntry::getOffset() const
{
    return m_offset | (unsigned long long)m_offsetHigh << 32;
}

unsigned CISGdbLitBlockEntry::getUncompressedSize() const
{
    return getSize();
}

CISGdbLitDirectory::CISGdbLitDirectory(CHeapObjectBasePointer *pointer, int blockAmount, int firstBlock, short entrySize,
                                       unsigned char skippedSize, unsigned char offsetFormat, unsigned char compressedSizeFormat, unsigned char sizeFormat,
                                       unsigned char flagsFormat, int packedEntries, CISGdbLitMainDirectory *mainDirectory)
    : CHeapObject(15, pointer), m_mainDirectory(mainDirectory), m_numberOfLitBlocks(blockAmount), m_firstBlock(firstBlock), m_loadedBlocks(blockAmount), m_packedEntries(packedEntries)
{
    m_entrySize = entrySize;
    m_skippedSize = skippedSize;
    m_offsetFormat = offsetFormat;
    m_compressedSizeFormat = compressedSizeFormat;
    m_sizeFormat = sizeFormat;
    m_flagsFormat = flagsFormat;
    m_litBlocks = (CISGdbLitBlockEntry *)(this + 1);
    for (int block = 0; block < blockAmount; block++)
        new (&m_litBlocks[block]) CISGdbLitBlockEntry;
}

CISGdbLitDirectory *CISGdbLitDirectory::create(CHeapObjectBasePointer *pointer, int blockAmount, int firstBlock,
                                               short entrySize, unsigned char skippedSize, unsigned char offsetFormat, unsigned char compressedSizeFormat,
                                               unsigned char sizeFormat, unsigned char flagsFormat, int packedEntries,
                                               CISGdbLitMainDirectory *mainDirectory)
{
    unsigned tableSize = blockAmount * sizeof(CISGdbLitBlockEntry);
    return new (mainDirectory->getManagement(), tableSize)
        CISGdbLitDirectory(pointer, blockAmount, firstBlock, entrySize, skippedSize, offsetFormat, compressedSizeFormat, sizeFormat,
                           flagsFormat, packedEntries, mainDirectory);
}

CISGdbLitDirectory::~CISGdbLitDirectory()
{
    for (int block = 0; block < m_numberOfLitBlocks; block++)
        m_litBlocks[block].~CISGdbLitBlockEntry();
}

void CISGdbLitDirectory::freeAll()
{
    for (int block = 0; block < m_numberOfLitBlocks; block++)
        m_litBlocks[block].m_block.reset();
}

int CISGdbLitDirectory::recover(int addressDifference)
{
    CGnTraceScope trace(&traceRecovery);
    unsigned size = m_size;
    if (size < m_numberOfLitBlocks * sizeof(CISGdbLitBlockEntry) + sizeof(CISGdbLitDirectory)) {
        GN_TRACE(&traceRecovery, GnStatus, (s_insufficientSizeForBlocks, m_numberOfLitBlocks));
        return 0;
    }
    if (!((char *)m_litBlocks + addressDifference == (char *)(this + 1)))
        GN_ASSERT(&traceRecovery, GnError, 193, s_charMLitBlocksAddrDifferenceCharThis, (s_illegalBlockDirectoryPointer));
    m_litBlocks = (CISGdbLitBlockEntry *)(this + 1);
    int block;
    for (block = 0; block < m_numberOfLitBlocks; block++) {
        if (!m_litBlocks[block].m_block.recover(addressDifference))
            return 0;
    }
    for (block = 0; block < m_numberOfLitBlocks; block++) {
        CISGdbLitBlock *litBlock = (CISGdbLitBlock *)m_litBlocks[block].m_block.m_object;
        if (litBlock && !litBlock->recover(addressDifference))
            return 0;
    }
    m_time = getHeapTime();
    return 1;
}

void CISGdbLitDirectory::getDataBlock(short blockIndex, unsigned long long *offset, int *size)
{
    CGnTraceScope trace(&traceGetDataBlockOfLitBlock);
    if (blockIndex < 0 || blockIndex >= m_numberOfLitBlocks) {
        if (!(blockIndex >= 0 && blockIndex < m_numberOfLitBlocks))
            GN_ASSERT(&traceGetDataBlockOfLitBlock, GnError, 236, s_blocknr0BlocknrMNumberOfLitBlocks, (s_invalidLitBlock));
        return;
    }
    CGnTraceNull nullTrace;
    const CISGdbLitBlockEntry &entry = m_litBlocks[blockIndex];
    *offset = entry.getOffset();
    *size = entry.getSize();
}

CISGdbLitBlockPointer CISGdbLitDirectory::getLitBlock(short blockIndex, int loadAndWait)
{
    CGnTraceScope trace(&traceGetLitBlock);
    if (blockIndex < 0 || blockIndex >= m_numberOfLitBlocks) {
        if (!(blockIndex >= 0 && blockIndex < m_numberOfLitBlocks))
            GN_ASSERT(&traceGetLitBlock, GnError, 257, s_blockIndex0BlockIndexMNumberOfLitBlocks, (s_invalidLitBlock));
        return CISGdbLitBlockPointer();
    }
    CGnTraceNull nullTrace;
    CISGdbLitBlockEntry &entry = m_litBlocks[blockIndex];
    if (!(entry.getOffset() != 0 && entry.getCompressedSize() < 0x10000))
        GN_ASSERT(&traceGetLitBlock, GnError, 263, s_vteGetOffset0VteGetCompressedSize0x10000, (s_invalidLitBlock));
    if (loadAndWait) {
        CISGdbLitBlockPointer block(entry.m_block, this, (CHeapJobQueue *)m_mainDirectory->getManagement(), blockIndex);
        return block;
    }
    CISGdbLitBlockPointer block(entry.m_block);
    return block;
}

int CISGdbLitDirectory::isInUse()
{
    if (CHeapObject::isInUse())
        return 1;
    for (int block = 0; block < m_numberOfLitBlocks; block++) {
        CHeapObject *object = m_litBlocks[block].m_block.m_object;
        if (object && object->isInUse())
            return 1;
    }
    return 0;
}

void CISGdbLitDirectory::move(CHeapObject *target)
{
    if (target) {
        for (int block = 0; block < m_numberOfLitBlocks; block++) {
            CHeapObject *object = m_litBlocks[block].m_block.m_object;
            if (object)
                object->setSelfReference(&((CISGdbLitDirectory *)target)->m_litBlocks[block].m_block);
        }
    } else {
        for (int block = 0; block < m_numberOfLitBlocks; block++)
            m_litBlocks[block].m_block.destroy();
    }
    CHeapObject::move(target);
}

void CISGdbLitDirectory::getDescription(char *description)
{
    int loaded = 0;
    for (int block = 0; block < m_numberOfLitBlocks; block++) {
        if (m_litBlocks[block].m_block.m_object)
            loaded++;
    }
    if (description)
        sprintf(description, s_refTableDirectoryEntriesFromLoaded, m_numberOfLitBlocks, m_firstBlock, loaded);
}
