/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV14CXacLayerGroup=0x0982bd40 _ZN14CXacLayerGroupC1EP6CXacDbP22CHeapObjectBasePointeriit=0x08cf0ea8 _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointer=0x08cf0e38 _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf0e44 _ZN19CXacDataBlockLoaderC1EP6CXacDbPKciiit=0x08cf0e7c _ZN19SXacLayerGroupEntryC1Eiii=0x08cf0e68 _ZN14CBlockIteratorC1EPKvj=0x080b625e strcmp=0x0804bcd4 __sdivsi3_i4=0x08048e3c _ZN20CXacDataBlockPointerC1Ev=0x082341d0 sprintf=0x0804bf58 */
#include "CXacDb.h"
#include "CBlockIterator.h"

extern "C" int strcmp(const char *a, const char *b);
extern "C" int sprintf(char *text, const char *format, ...);

inline void *operator new(unsigned, void *memory) throw() { return memory; }

extern const CGnTraceContext traceCreate __asm__("d_0982bfe4");
extern const CGnTraceContext traceLoadObject __asm__("d_0982bff0");
extern const CGnTraceContext traceInitialize __asm__("d_0982bffc");
extern const CGnTraceContext traceGetBlock __asm__("d_0982c008");
extern const CGnTraceContext traceGetNames __asm__("d_0982c014");
extern const char s_fileName[] __asm__("s_0982bdd8");
extern const char s_allocationFailed[] __asm__("s_0982bde4");
extern const char s_isNotFree[] __asm__("s_0982beb4");
extern const char s_mustNotBeFree[] __asm__("s_0982bec0");
extern const char s_magic[] __asm__("s_0982bef0");
extern const char s_wrongHeader[] __asm__("s_0982bf04");
extern const char s_blockNotFound[] __asm__("s_0982bfac");
extern const char s_namesNotFound[] __asm__("s_0982bfc8");

CXacLayerGroup::CXacLayerGroup(CXacDb *database, CHeapObjectBasePointer *pointer, int group, int layer,
                               UInt16 featureAmount)
    : CHeapObject(Type, pointer), m_database(database), m_group(group), m_layer(layer),
      m_featureAmount(featureAmount), m_blocks(0), m_names(0), m_48(0)
{
}

CXacLayerGroup *CXacLayerGroup::create(CXacDb *database, CHeapObjectBasePointer *const pointer, int group, int layer,
                                       int featureAmount)
{
    CGnTraceScope trace(&traceCreate);
    char fileName[MaximumPathSize];
    sprintf(fileName, s_fileName, database->getFileName(), layer, group + 1);
    unsigned fileSize = featureAmount * EntrySize + HeaderSize;
    unsigned additional = getAdditionalSize(featureAmount);
    if (additional < fileSize)
        additional = fileSize;
    CXacLayerGroup *layerGroup = new (database->getManagement(), additional)
        CXacLayerGroup(database, pointer, group, layer, featureAmount);
    if (!layerGroup) {
        GN_TRACE(&traceCreate, GnError, (s_allocationFailed, fileSize));
        return 0;
    }
    char *data = reinterpret_cast<char *>(layerGroup) + additional + sizeof(CXacLayerGroup);
    data -= fileSize;
    GN_DISABLED_TRACE(&traceCreate);
    layerGroup->addReference();
    CHeapJobBase *job = CXacFileJob::create(database->getFileLoader(), fileName, 0, fileSize, data);
    if (job && !pointer->startLoading(job, database->getManagement(), layerGroup)) {
        layerGroup->release();
        layerGroup = 0;
    }
    return layerGroup;
}

Bool CXacLayerGroupLoader::loadObject(CHeapObjectBasePointer *pointer, void *context)
{
    CGnTraceScope trace(&traceLoadObject);
    Bool isLoaded = false;
    if (CXacLayerGroup::create(m_database, pointer, m_group, m_layer, m_featureAmount)) {
        isLoaded = pointer->waitForLoading(m_database->getManagement());
        pointer->lock();
    }
    return isLoaded;
}

void CXacLayerGroup::initialize(CHeapJobBase *job)
{
    CGnTraceScope trace(&traceInitialize);
    if (isFree())
        GN_ASSERT(&traceInitialize, GnError, 118, s_isNotFree, (s_mustNotBeFree));
    const char *data = static_cast<const char *>(static_cast<CXacFileJob *>(job)->m_memory);
    if (strcmp(data, s_magic)) {
        GN_TRACE(&traceInitialize, GnError, (s_wrongHeader));
        m_featureAmount = 0;
        return;
    }
    CBlockIterator iterator(data + HeaderSize, 0);
    m_blocks = reinterpret_cast<SXacLayerGroupEntry *>(this + 1);
    m_names = reinterpret_cast<SXacLayerGroupEntry *>(this + 1) + m_featureAmount;
    SXacLayerGroupEntry *block = m_blocks;
    SXacLayerGroupEntry *names = m_names;
    for (int i = 0; i < m_featureAmount; i++, block++, names++) {
        int feature = iterator.readUInt16();
        iterator.m_data += 2;
        iterator.m_size -= 2;
        int offset = iterator.readUInt32();
        int size = iterator.readUInt32();
        new (block) SXacLayerGroupEntry(offset, size, feature);
        offset += size;
        size = iterator.readUInt32();
        new (names) SXacLayerGroupEntry(offset, size, feature);
    }
}

bool CXacLayerGroup::recoverPointers(int offset)
{
    for (int i = 0; i < m_featureAmount; i++) {
        if (!m_blocks[i].m_pointer.recover(offset))
            return false;
        if (!m_names[i].m_pointer.recover(offset))
            return false;
    }
    return true;
}

int CXacLayerGroup::checkIsFree()
{
    if (m_references || m_time == -1)
        return false;
    if (m_blocks) {
        for (int i = 0; i < m_featureAmount; i++) {
            if (!m_blocks[i].isFree())
                return false;
            if (!m_names[i].isFree())
                return false;
        }
    }
    return true;
}

void CXacLayerGroup::resetPointers()
{
    if (m_blocks) {
        for (int i = 0; i < m_featureAmount; i++) {
            m_blocks[i].m_pointer.reset();
            m_names[i].m_pointer.reset();
        }
    }
}

void CXacLayerGroup::move(CXacLayerGroup *target)
{
    if (target) {
        for (int i = 0; i < m_featureAmount; i++) {
            if (m_blocks[i].m_pointer.m_object)
                m_blocks[i].m_pointer.m_object->setSelfReference(&target->m_blocks[i].m_pointer);
            if (m_names[i].m_pointer.m_object)
                m_names[i].m_pointer.m_object->setSelfReference(&target->m_names[i].m_pointer);
        }
    } else {
        resetPointers();
    }
    CHeapObject::move(target);
}

SXacLayerGroupEntry *CXacLayerGroup::find(SXacLayerGroupEntry *entries, UInt16 feature)
{
    int first = entries[0].m_feature;
    int amount = m_featureAmount;
    int last = entries[amount - 1].m_feature;
    int index = (feature - first) * amount / (last - first + 1);
    int isOutside = (index >= amount) | (index < 0);
    if (isOutside)
        return 0;
    if (entries[index].m_feature == feature)
        return &entries[index];
    if (entries[index].m_feature > feature) {
        while (index > 0) {
            index--;
            if (entries[index].m_feature == feature)
                return &entries[index];
        }
    } else if (entries[index].m_feature < feature) {
        while (index < m_featureAmount - 1) {
            index++;
            if (entries[index].m_feature == feature)
                return &entries[index];
        }
    }
    return 0;
}

CXacDataBlockPointer CXacLayerGroup::getBlock(int feature, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetBlock);
    SXacLayerGroupEntry *entry = find(m_blocks, feature);
    if (!entry) {
        GN_TRACE(&traceGetBlock, GnError, (s_blockNotFound, feature));
        return CXacDataBlockPointer();
    }
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_fileName, m_database->getFileName(), m_layer, m_group + 1);
        CXacDataBlockLoader loader(m_database, fileName, entry->m_offset, entry->m_size, XacBlock, 0);
        return CXacDataBlockPointer(&entry->m_pointer, &loader, m_database->getManagement(), 0);
    }
    return CXacDataBlockPointer(&entry->m_pointer);
}

CXacDataBlockPointer CXacLayerGroup::getNames(int feature, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetNames);
    SXacLayerGroupEntry *entry = find(m_names, feature);
    if (!entry) {
        GN_TRACE(&traceGetNames, GnError, (s_namesNotFound, feature));
        return CXacDataBlockPointer();
    }
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_fileName, m_database->getFileName(), m_layer, m_group + 1);
        CXacDataBlockLoader loader(m_database, fileName, entry->m_offset, entry->m_size, XacNames, 0);
        return CXacDataBlockPointer(&entry->m_pointer, &loader, m_database->getManagement(), 0);
    }
    return CXacDataBlockPointer(&entry->m_pointer);
}
