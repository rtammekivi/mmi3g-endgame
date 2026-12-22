/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZTV6CXacFe=0x0982d374 _ZN6CXacFeC1EP6CXacDbP11SXacFeature=0x08cf5380 _ZN6CXacFeD1Ev=0x08cf61a8 _ZN6CXacFeD0Ev=0x08cf6230 _ZN11SXacFeEntryC1Ev=0x08cf5370 _ZN15CXacBasePointerC1Ev=0x080b8be0 _ZN15CXacBasePointerD1Ev=0x080b8bec _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN14CBlockIteratorC1EPKvj=0x080b625e sprintf=0x0804bf58 */
#include "CXacFe.h"
#include "CBlockIterator.h"

extern "C" int sprintf(char *text, const char *format, ...);

void readData(CBlockIterator *iterator, void *data, unsigned size) __asm__("FUN_080b626c");

extern const CGnTraceContext traceInitialize __asm__("d_0982d5ac");
extern const char s_headerFile[] __asm__("s_0982d3a8");
extern const char s_isNotFree[] __asm__("s_0982d418");
extern const char s_mustNotBeFree[] __asm__("s_0982d424");

CXacFe::CXacFe(CXacDb *database, SXacFeature *feature)
    : CHeapObject(Type, &feature->m_pointer), m_database(database), m_feature(feature), m_vectorBlocks(0),
      m_lastVectorBlock(-1)
{
}

CXacFe *CXacFe::create(CXacDb *database, SXacFeature *feature, const char *name, int offset, int size)
{
    char fileName[MaximumPathSize];
    sprintf(fileName, s_headerFile, name);
    int additional = 0;
    for (int i = 0; i < SXacFeature::LayerAmount; i++)
        additional += feature->m_layers[i].m_blockAmount * sizeof(SXacFeEntry);
    if (additional < size)
        additional = size;
    CXacFe *object = new (database->getManagement(), additional) CXacFe(database, feature);
    if (!object)
        return 0;
    object->addReference();
    char *memoryEnd = reinterpret_cast<char *>(object) + sizeof(CXacFe) + additional;
    CXacFileJob *job = CXacFileJob::create(database->getFileLoader(), fileName, offset, size, memoryEnd - size);
    if (!job || !feature->m_pointer.startLoading(job, database->getManagement(), object)) {
        object->release();
        object = 0;
    }
    return object;
}

void CXacFe::onLoaded(CHeapJobBase *job)
{
    CGnTraceScope trace(&traceInitialize);
    if (isFree())
        GN_ASSERT(&traceInitialize, GnError, 89, s_isNotFree, (s_mustNotBeFree));
    CXacFileJob *fileJob = static_cast<CXacFileJob *>(job);
    CBlockIterator iterator(fileJob->m_memory, 0);
    readData(&iterator, m_name, sizeof(m_name));
    m_minY = iterator.readUInt32();
    m_minX = iterator.readUInt32();
    m_maxY = iterator.readUInt32();
    m_maxX = iterator.readUInt32();
    m_entries[0].m_offset = iterator.readUInt32();
    m_entries[0].m_size = iterator.readUInt32();
    m_entries[1].m_offset = iterator.readUInt32();
    m_entries[1].m_size = iterator.readUInt32();
    m_entries[2].m_offset = iterator.readUInt32();
    m_entries[2].m_size = iterator.readUInt32();
    m_entries[3].m_offset = iterator.readUInt32();
    m_entries[3].m_size = iterator.readUInt32();
    m_entries[4].m_offset = iterator.readUInt32();
    m_entries[4].m_size = iterator.readUInt32();
    m_entries[5].m_offset = iterator.readUInt32();
    m_entries[5].m_size = iterator.readUInt32();
    m_56 = iterator.readUInt32();
    m_60 = iterator.readUInt32();
    if (fileJob->m_loadedSize < 84) {
        m_entries[6].m_offset = 0;
        m_entries[6].m_size = 0;
    } else {
        m_entries[6].m_offset = iterator.readUInt32();
        m_entries[6].m_size = iterator.readUInt32();
    }
    if (fileJob->m_loadedSize < 92) {
        m_entries[7].m_offset = 0;
        m_entries[7].m_size = 0;
    } else {
        m_entries[7].m_offset = iterator.readUInt32();
        m_entries[7].m_size = iterator.readUInt32();
    }
    SXacFeEntry *block = reinterpret_cast<SXacFeEntry *>(this + 1);
    m_vectorBlocks = block;
    for (int i = 0; i < m_feature->m_layers[0].m_blockAmount; i++) {
        new (block) SXacFeEntry;
        block++;
    }
}

Bool CXacFe::recoverPointers(int offset)
{
    int i;
    for (i = 0; i < EntryAmount; i++) {
        if (!m_entries[i].m_pointer.recover(offset))
            return false;
    }
    if (!m_vectorBlocks)
        return false;
    for (i = 0; i < m_feature->m_layers[0].m_blockAmount; i++) {
        if (!m_vectorBlocks[i].m_pointer.recover(offset))
            return false;
    }
    if (!m_zfnBlocks[0].recover(offset))
        return false;
    if (!m_zfnBlocks[1].recover(offset))
        return false;
    if (!m_layer0Blocks.recover(offset))
        return false;
    if (!m_layer1Index.recover(offset))
        return false;
    if (!m_layer1Blocks.recover(offset))
        return false;
    return true;
}

inline Bool isPointerFree(const CHeapObjectBasePointer &pointer)
{
    return !pointer.m_object || pointer.m_object->isFree();
}

int CXacFe::isFree()
{
    if (m_references || m_time == -1)
        return false;
    int i;
    for (i = 0; i < EntryAmount; i++) {
        if (!isPointerFree(m_entries[i].m_pointer))
            return false;
    }
    if (m_vectorBlocks) {
        for (i = 0; i < m_feature->m_layers[0].m_blockAmount; i++) {
            if (!isPointerFree(m_vectorBlocks[i].m_pointer))
                return false;
        }
    }
    if (!isPointerFree(m_zfnBlocks[0]))
        return false;
    if (!isPointerFree(m_zfnBlocks[1]))
        return false;
    if (!isPointerFree(m_layer0Blocks))
        return false;
    if (!isPointerFree(m_layer1Index))
        return false;
    if (!isPointerFree(m_layer1Blocks))
        return false;
    return true;
}

void CXacFe::resetPointers()
{
    int i;
    for (i = 0; i < EntryAmount; i++)
        m_entries[i].m_pointer.destroy();
    if (m_vectorBlocks) {
        for (i = 0; i < m_feature->m_layers[0].m_blockAmount; i++)
            m_vectorBlocks[i].m_pointer.destroy();
        m_vectorBlocks = 0;
    }
    m_zfnBlocks[0].destroy();
    m_zfnBlocks[1].destroy();
    m_layer1Index.destroy();
    m_layer1Blocks.destroy();
}

void CXacFe::move(CHeapObject *object)
{
    CXacFe *target = static_cast<CXacFe *>(object);
    if (target) {
        int i;
        for (i = 0; i < EntryAmount; i++)
            if (m_entries[i].m_pointer.getObject())
                m_entries[i].m_pointer.getObject()->setSelfReference(&target->m_entries[i].m_pointer);
        for (i = 0; i < m_feature->m_layers[0].m_blockAmount; i++)
            if (m_vectorBlocks[i].m_pointer.getObject())
                m_vectorBlocks[i].m_pointer.getObject()->setSelfReference(&target->m_vectorBlocks[i].m_pointer);
        if (m_zfnBlocks[0].getObject())
            m_zfnBlocks[0].getObject()->setSelfReference(&target->m_zfnBlocks[0]);
        if (m_zfnBlocks[1].getObject())
            m_zfnBlocks[1].getObject()->setSelfReference(&target->m_zfnBlocks[1]);
        if (m_layer0Blocks.getObject())
            m_layer0Blocks.getObject()->setSelfReference(&target->m_layer0Blocks);
        if (m_layer1Index.getObject())
            m_layer1Index.getObject()->setSelfReference(&target->m_layer1Index);
        if (m_layer1Blocks.getObject())
            m_layer1Blocks.getObject()->setSelfReference(&target->m_layer1Blocks);
    } else {
        resetPointers();
    }
    CHeapObject::move(target);
}

CXacFe::~CXacFe()
{
}
