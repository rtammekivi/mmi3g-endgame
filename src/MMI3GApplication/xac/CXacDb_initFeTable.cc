/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN10CXacBufferC1Ej=0x0924b5dc _ZN10CXacBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN11SXacFeatureC1Ev=0x08cf1838 _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 sprintf=0x0804bf58 */
#include "CXacDb.h"
#include "CBlockIterator.h"

extern "C" int sprintf(char *text, const char *format, ...);

inline void *operator new(unsigned, void *memory) throw() { return memory; }

void setIteratorData(CBlockIterator *iterator, const void *data, unsigned size) __asm__("FUN_080b6264");
char *alignLevel3Groups(void *pointer) __asm__("FUN_08cf31ec");

extern const CGnTraceContext traceInitFeTable __asm__("d_0982cb0c");
extern const char s_empty[] __asm__("s_0982c06c");
extern const char s_headerFile[] __asm__("s_0982c1f0");
extern const char s_isKnownBlock[] __asm__("s_0982c850");
extern const char s_wrongFeatureGroupVersion[] __asm__("s_0982c870");
extern const char s_isFeatureGroupVersion[] __asm__("s_0982c888");
extern const char s_tooManyFeatureGroups[] __asm__("s_0982c8a8");
extern const char s_false[] __asm__("s_0982c8bc");
extern const char s_wrongSign[] __asm__("s_0982c8c4");
extern const char s_illegalFeature[] __asm__("s_0982c8d0");
extern const char s_wrongLevel3GroupVersion[] __asm__("s_0982c8e4");
extern const char s_isLevel3GroupVersion[] __asm__("s_0982c8fc");
extern const char s_tooManyLevel3Groups[] __asm__("s_0982c91c");

enum {
    FeatureEntrySize = 44,
    FeatureHeaderSize = 24,
    FeatureGroupHeaderSize = 36,
    Level3GroupHeaderSize = 28,
    MaximumGroupAmount = 128,
    GroupSign = 0x4752
};

Bool CXacDb::initFeTable()
{
    CGnTraceScope trace(&traceInitFeTable);
    char fileName[MaximumPathSize];
    CXacBuffer buffer(m_featureAmount * FeatureEntrySize);
    sprintf(fileName, s_headerFile, m_name);
    Bool result;
    int i;
    for (i = 0; i < m_featureAmount; i++)
        new (&m_features[i]) SXacFeature;
    for (int layer = 0; layer < SXacFeature::LayerAmount; layer++) {
        int offset = m_sections[layer + 2] + FeatureHeaderSize;
        result = CXacFileJob::readFromFile(m_fileLoader, m_heap, fileName, m_featureAmount * FeatureEntrySize,
                                       offset, buffer.getData());
        if (!result)
            return false;
        CBlockIterator iterator(buffer.getData(), 0);
        for (i = 0; i < m_featureAmount; i++) {
            SXacFeature *feature = &m_features[i];
            setIteratorData(&iterator, buffer.getData() + i * FeatureEntrySize, 0);
            if (layer == 0) {
                feature->m_bounds[0] = iterator.readUInt32();
                feature->m_bounds[1] = iterator.readUInt32();
                feature->m_bounds[2] = iterator.readUInt32();
                feature->m_bounds[3] = iterator.readUInt32();
            } else {
                iterator.m_data += 16;
                iterator.m_size -= 16;
            }
            SXacFeatureLayer *featureLayer = &feature->m_layers[layer];
            featureLayer->m_blockAmount = iterator.readUInt16();
            featureLayer->m_firstBlock = iterator.readUInt16();
            featureLayer->m_blocks.m_offset = iterator.readUInt32();
            featureLayer->m_blocks.m_size = iterator.readUInt32();
            featureLayer->m_names.m_offset = iterator.readUInt32();
            featureLayer->m_names.m_size = iterator.readUInt32();
            featureLayer->m_index.m_offset = iterator.readUInt32();
            featureLayer->m_index.m_size = iterator.readUInt32();
            feature->m_featureGroup = -1;
            unsigned end = feature->m_layers[layer].m_firstBlock + feature->m_layers[layer].m_blockAmount;
            if (end > m_blockAmount)
                GN_ASSERT(&traceInitFeTable, GnError, 481, s_isKnownBlock, (s_empty));
            for (unsigned block = feature->m_layers[layer].m_firstBlock; block < end; block++)
                m_blockFeatures[block] = i;
        }
    }
    result = CXacFileJob::readFromFile(m_fileLoader, m_heap, fileName, FeatureGroupHeaderSize, m_sections[6],
                                   buffer.getData());
    if (!result)
        return false;
    CBlockIterator iterator(buffer.getData() + 16, 0);
    int size = iterator.readUInt32();
    result = CXacFileJob::readFromFile(m_fileLoader, m_heap, fileName, size - 16, m_sections[6] + FeatureGroupHeaderSize,
                                   buffer.getData() + FeatureGroupHeaderSize);
    if (!result)
        return false;
    setIteratorData(&iterator, buffer.getData() + 20, 0);
    int version = static_cast<short>(iterator.readUInt16());
    if (!(version >= 1 && version <= 4))
        GN_ASSERT(&traceInitFeTable, GnError, 509, s_isFeatureGroupVersion, (s_wrongFeatureGroupVersion));
    int position = iterator.readUInt32();
    UInt16 &target = m_featureGroupAmount;
    unsigned groupAmount = iterator.readUInt16();
    target = groupAmount;
    if (groupAmount > MaximumGroupAmount) {
        GN_ASSERT(&traceInitFeTable, GnError, 515, s_false, (s_tooManyFeatureGroups));
        m_featureGroupAmount = MaximumGroupAmount;
    }
    m_level3Groups = reinterpret_cast<SXacLevel3Group *>(alignLevel3Groups(m_featureGroups + m_featureGroupAmount));
    setIteratorData(&iterator, buffer.getData() + position, 0);
    for (int group = 0; group < m_featureGroupAmount; group++) {
        new (&m_featureGroups[group]) SXacFeatureGroup;
        if (iterator.readUInt16() != GroupSign) {
            GN_ASSERT(&traceInitFeTable, GnError, 531, s_false, (s_wrongSign));
            return false;
        }
        position += iterator.readUInt16();
        int number = iterator.readUInt16();
        int amount = iterator.readUInt16();
        for (i = 0; i < amount; i++) {
            unsigned feature = iterator.readUInt16();
            if (m_featureAmount <= feature) {
                GN_ASSERT(&traceInitFeTable, GnError, 542, s_false, (s_illegalFeature));
                return false;
            }
            m_features[feature].m_featureGroup = number;
        }
        setIteratorData(&iterator, buffer.getData() + position, 0);
    }
    result = CXacFileJob::readFromFile(m_fileLoader, m_heap, fileName, Level3GroupHeaderSize, m_sections[7],
                                   buffer.getData());
    if (!result)
        return false;
    setIteratorData(&iterator, buffer.getData() + 16, 0);
    size = iterator.readUInt32();
    result = CXacFileJob::readFromFile(m_fileLoader, m_heap, fileName, size - 8, m_sections[7] + Level3GroupHeaderSize,
                                   buffer.getData() + Level3GroupHeaderSize);
    if (!result)
        return false;
    setIteratorData(&iterator, buffer.getData() + 20, 0);
    version = static_cast<short>(iterator.readUInt16());
    if (!(version >= 1 && version <= 3))
        GN_ASSERT(&traceInitFeTable, GnError, 571, s_isLevel3GroupVersion, (s_wrongLevel3GroupVersion));
    position = iterator.readUInt32();
    UInt16 &level3Target = m_level3GroupAmount;
    unsigned level3Amount = iterator.readUInt16();
    level3Target = level3Amount;
    if (level3Amount > MaximumGroupAmount) {
        GN_ASSERT(&traceInitFeTable, GnError, 579, s_false, (s_tooManyLevel3Groups));
        m_level3GroupAmount = MaximumGroupAmount;
    }
    setIteratorData(&iterator, buffer.getData() + position, 0);
    for (int group = 0; group < m_level3GroupAmount; group++) {
        new (&m_level3Groups[group]) SXacLevel3Group;
        if (iterator.readUInt16() != GroupSign) {
            GN_ASSERT(&traceInitFeTable, GnError, 593, s_false, (s_wrongSign));
            result = false;
            break;
        }
        position += iterator.readUInt16();
        int number = iterator.readUInt16();
        int amount = iterator.readUInt16();
        m_level3Groups[group].m_featureAmount = amount;
        for (i = 0; i < amount; i++) {
            unsigned feature = iterator.readUInt16();
            if (m_featureAmount <= feature) {
                GN_ASSERT(&traceInitFeTable, GnError, 607, s_false, (s_illegalFeature));
                result = false;
                break;
            }
            m_features[feature].m_level3Group = number;
        }
        setIteratorData(&iterator, buffer.getData() + position, 0);
    }
    return result;
}
