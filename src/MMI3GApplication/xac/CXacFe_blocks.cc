/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN20CXacDataBlockPointerC1Ev=0x082341d0 _ZN20CXacDataBlockPointerC1ERKS_=0x08cc4888 _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointer=0x08cf0e38 _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf0e44 _ZN22CHeapObjectPointerBaseD2Ev=0x08cc48ec _ZN22CHeapObjectPointerBaseC2ERKS_=0x08cc4888 _ZN19CXacDataBlockLoaderC1EP6CXacDbPKciiit=0x08cf0e7c _ZN14CBlockIteratorC1EPKvj=0x080b625e sprintf=0x0804bf58 */
#include "CXacFe.h"
#include "CBlockIterator.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceGetVectorBlock __asm__("d_0982d5b8");
extern const CGnTraceContext traceGetZfnBlock __asm__("d_0982d5c4");
extern const char s_vectorBlocks[] __asm__("s_0982d4b4");
extern const char s_notInitialized[] __asm__("s_0982d4c4");
extern const char s_empty[] __asm__("s_0982d4dc");
extern const char s_blockRange[] __asm__("s_0982d4e0");
extern const char s_layer0File[] __asm__("s_0982d518");
extern const char s_layerRange[] __asm__("s_0982d570");
extern const char s_layerFile[] __asm__("s_0982d58c");
extern const char s_layer1File[] __asm__("s_0982d59c");

CXacDataBlockPointer CXacFe::getVectorBlock(int block, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetVectorBlock);
    if (!m_vectorBlocks)
        GN_ASSERT(&traceGetVectorBlock, GnError, 313, s_vectorBlocks, (s_notInitialized));
    if (!(block >= 0 && block < m_feature->m_layers[0].m_blockAmount))
        GN_ASSERT(&traceGetVectorBlock, GnError, 314, s_blockRange, (s_empty));
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_layer0File, m_database->getFileName(), m_name);
        if (block > m_lastVectorBlock) {
            GN_DISABLED_TRACE(&traceGetVectorBlock);
            GN_DISABLED_TRACE(&traceGetVectorBlock);
            int offset;
            if (m_lastVectorBlock < 0)
                offset = m_feature->m_layers[0].m_blocks.m_offset;
            else
                offset = m_vectorBlocks[m_lastVectorBlock].m_offset + m_vectorBlocks[m_lastVectorBlock].m_size;
            for (int i = m_lastVectorBlock + 1; i <= block; i++) {
                SXacFeEntry *entry = &m_vectorBlocks[i];
                char header[20];
                if (!CXacFileJob::readFromFile(m_database->getFileLoader(), m_database->getManagement(), fileName,
                                               sizeof(header), offset, header))
                    return CXacDataBlockPointer();
                GN_DISABLED_TRACE(&traceGetVectorBlock);
                CBlockIterator iterator(header + 16, 0);
                int size = iterator.readUInt32() + 20;
                entry->m_offset = offset;
                entry->m_size = size;
                CXacDataBlockLoader loader(m_database, fileName, entry->m_offset, size, XacBlock, 0);
                CXacDataBlockPointer pointer(&entry->m_pointer, &loader, m_database->getManagement(), 0);
                offset += size;
            }
            m_lastVectorBlock = block;
        }
        CXacDataBlockLoader loader(m_database, fileName, m_vectorBlocks[block].m_offset,
                                   m_vectorBlocks[block].m_size, XacBlock, 0);
        CXacDataBlockPointer pointer(&m_vectorBlocks[block].m_pointer, &loader, m_database->getManagement(), 0);
        return pointer;
    }
    return CXacDataBlockPointer(&m_vectorBlocks[block].m_pointer);
}

CXacDataBlockPointer CXacFe::getZfnBlock(int layer, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetZfnBlock);
    if (!m_vectorBlocks)
        GN_ASSERT(&traceGetZfnBlock, GnError, 371, s_vectorBlocks, (s_notInitialized));
    if (!(layer == 0 || layer == 1))
        GN_ASSERT(&traceGetZfnBlock, GnError, 372, s_layerRange, (s_empty));
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_layerFile, m_database->getFileName(), m_name, layer + 1);
        GN_DISABLED_TRACE(&traceGetZfnBlock);
        CXacDataBlockLoader loader(m_database, fileName, m_feature->m_layers[layer].m_names.m_offset,
                                   m_feature->m_layers[layer].m_names.m_size, XacNames, 0);
        return CXacDataBlockPointer(&m_zfnBlocks[layer], &loader, m_database->getManagement(), 0);
    }
    return CXacDataBlockPointer(&m_zfnBlocks[layer]);
}

CXacDataBlockPointer CXacFe::getLayer1Blocks(Bool loadAndWait)
{
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_layer1File, m_database->getFileName(), m_name);
        GN_DISABLED_TRACE(&traceGetZfnBlock);
        CXacDataBlockLoader loader(m_database, fileName, m_feature->m_layers[1].m_blocks.m_offset,
                                   m_feature->m_layers[1].m_blocks.m_size, XacBlock, 0);
        return CXacDataBlockPointer(&m_layer1Blocks, &loader, m_database->getManagement(), 0);
    }
    return CXacDataBlockPointer(&m_layer1Blocks);
}

CXacDataBlockPointer CXacFe::getLayer0Blocks(Bool loadAndWait)
{
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_layer0File, m_database->getFileName(), m_name);
        GN_DISABLED_TRACE(&traceGetZfnBlock);
        CXacDataBlockLoader loader(m_database, fileName, m_feature->m_layers[0].m_blocks.m_offset,
                                   m_feature->m_layers[0].m_blocks.m_size, XacBlock, 0);
        return CXacDataBlockPointer(&m_layer0Blocks, &loader, m_database->getManagement(), 0);
    }
    return CXacDataBlockPointer(&m_layer0Blocks);
}

CXacDataBlockPointer CXacFe::getLayer1Index(Bool loadAndWait)
{
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_layer1File, m_database->getFileName(), m_name);
        GN_DISABLED_TRACE(&traceGetZfnBlock);
        CXacDataBlockLoader loader(m_database, fileName, m_feature->m_layers[1].m_index.m_offset,
                                   m_feature->m_layers[1].m_index.m_size, XacIndex, 0);
        return CXacDataBlockPointer(&m_layer1Index, &loader, m_database->getManagement(), 0);
    }
    return CXacDataBlockPointer(&m_layer1Index);
}

CXacDataBlockPointer CXacFe::getEntry(int index, Bool loadAndWait)
{
    SXacFeEntry *entry = &m_entries[index];
    CHeapObjectBasePointer *pointer = &entry->m_pointer;
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_layer0File, m_database->getFileName(), m_name);
        GN_DISABLED_TRACE(&traceGetZfnBlock);
        CXacDataBlockLoader loader(m_database, fileName, entry->m_offset, entry->m_size, XacBlock, 0);
        return CXacDataBlockPointer(pointer, &loader, m_database->getManagement(), 0);
    }
    return CXacDataBlockPointer(pointer);
}
