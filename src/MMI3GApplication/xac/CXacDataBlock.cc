/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV13CXacDataBlock=0x0982cd7c _ZN13CXacDataBlockC1EP6CXacDbiP22CHeapObjectBasePointerit=0x08cf4568 _ZN14CBlockIteratorC1EPKvj=0x080b625e strcmp=0x0804bcd4 __sdivsi3_i4=0x08048e3c */
#include "CXacDb.h"
#include "CBlockIterator.h"

extern "C" int strcmp(const char *a, const char *b);

extern const CGnTraceContext traceGetAdditionalSize __asm__("d_0982d138");
extern const CGnTraceContext traceBuildTable __asm__("d_0982d144");
extern const CGnTraceContext tracePrintTable __asm__("d_0982d150");
extern const CGnTraceContext traceGetComponent __asm__("d_0982d15c");
extern const char s_noFeatures[] __asm__("s_0982ce50");
extern const char s_empty[] __asm__("s_0982ce5c");
extern const char s_isBlockSubType[] __asm__("s_0982cea8");
extern const char s_isLayer1SubType[] __asm__("s_0982cec8");
extern const char s_false[] __asm__("s_0982cee4");
extern const char s_wrongSubType[] __asm__("s_0982ceec");
extern const char s_hasNoFeatures[] __asm__("s_0982cf60");
extern const char s_hasFeatures[] __asm__("s_0982cf70");
extern const char s_layer1Title[] __asm__("s_0982cf7c");
extern const char s_blockTitle[] __asm__("s_0982cf90");
extern const char s_nameTitle[] __asm__("s_0982cfa4");
extern const char s_isSizeValid[] __asm__("s_0982cfb8");
extern const char s_headerTitle[] __asm__("s_0982cfc4");
extern const char s_description[] __asm__("s_0982d024");
extern const char s_tableTitle[] __asm__("s_0982d04c");
extern const char s_tableEntry[] __asm__("s_0982d058");
extern const char s_featureOutOfRange[] __asm__("s_0982d0cc");
extern const char s_featureNotFound[] __asm__("s_0982d104");

CXacDataBlock::CXacDataBlock(CXacDb *database, int subType, CHeapObjectBasePointer *pointer, int size,
                             UInt16 featureAmount)
    : CHeapObject(Type, pointer), m_database(database), m_subType(subType), m_dataSize(size),
      m_featureAmount(featureAmount), m_blockAmount(0), m_nameAmount(0)
{
    m_data = reinterpret_cast<char *>(this + 1);
    m_table = reinterpret_cast<SXacComponent *>(m_data + size);
}

unsigned long CXacDataBlock::getAdditionalSize(UInt16 featureAmount, int subType)
{
    CGnTraceScope trace(&traceGetAdditionalSize);
    if (subType == XacMultiBlockNames)
        return featureAmount * 2 * sizeof(SXacComponent);
    if (subType == XacMultiLayer1)
        return featureAmount * sizeof(SXacComponent);
    if (featureAmount)
        GN_ASSERT(&traceGetAdditionalSize, GnError, 71, s_noFeatures, (s_empty));
    return 0;
}

const char *CXacDataBlock::skipBlocks(const char *data, int amount)
{
    if (data) {
        for (int i = 0; i < amount; i++) {
            CBlockIterator iterator(data + 16, 0);
            data += iterator.readUInt32() + 20;
        }
    }
    return data;
}

void CXacDataBlock::move(CXacDataBlock *target)
{
    m_database->countMove();
    if (target) {
        int offset = reinterpret_cast<char *>(target) - reinterpret_cast<char *>(this);
        m_data += offset;
        m_table += offset;
    }
    CHeapObject::move(target);
}

void CXacDataBlock::buildTable()
{
    CGnTraceScope trace(&traceBuildTable);
    if (m_subType != XacMultiBlockNames && m_subType != XacMultiLayer1) {
        if (m_featureAmount)
            GN_ASSERT(&traceBuildTable, GnError, 231, s_hasNoFeatures, (s_empty));
        return;
    }
    if (!m_featureAmount)
        GN_ASSERT(&traceBuildTable, GnError, 234, s_hasFeatures, (s_empty));
    int feature = 0;
    const char *blockTitle;
    const char *nameTitle;
    if (m_subType == XacMultiLayer1) {
        blockTitle = s_layer1Title;
        nameTitle = s_layer1Title;
    } else {
        blockTitle = s_blockTitle;
        nameTitle = s_nameTitle;
    }
    SXacComponent *block = m_table;
    SXacComponent *name = block + m_featureAmount;
    SXacComponent *blockEnd = name;
    SXacComponent *nameEnd = name + m_featureAmount;
    const char *data = m_data;
    while ((unsigned)(data - m_data) < m_dataSize) {
        CBlockIterator iterator(data + 16, 0);
        unsigned size = iterator.readUInt32() + 20;
        if (size < 20) {
            GN_ASSERT(&traceBuildTable, GnError, 258, s_isSizeValid, (s_empty));
            break;
        }
        if (!strcmp(data, s_headerTitle)) {
            iterator.advance(2);
            feature = static_cast<short>(iterator.readUInt16());
        } else if (__builtin_expect(!strcmp(data, blockTitle), 1)) {
            if (block >= blockEnd)
                break;
            block->m_feature = feature;
            block->m_data = data;
            block++;
        } else if (!strcmp(data, nameTitle)) {
            if (name >= nameEnd)
                break;
            name->m_feature = feature;
            name->m_data = data;
            name++;
        }
        data += size;
    }
    m_blockAmount = block - m_table;
    m_nameAmount = name - m_table - m_featureAmount;
}

void CXacDataBlock::printTable()
{
    CGnTraceScope trace(&tracePrintTable);
    GN_TRACE(&tracePrintTable, 64, (s_description, m_subType, m_dataSize, m_data, m_featureAmount));
    GN_TRACE(&tracePrintTable, 64, (s_tableTitle));
    for (int i = 0; i < m_featureAmount; i++)
        GN_TRACE(&tracePrintTable, 64, (s_tableEntry, i, m_table[i].m_feature, m_table[i].m_data));
}

const char *CXacDataBlock::getComponent(int kind, UInt16 feature)
{
    CGnTraceScope trace(&traceGetComponent);
    SXacComponent *table;
    int amount;
    switch (kind) {
    case 0:
        table = m_table;
        amount = m_blockAmount;
        if (m_subType != XacMultiBlockNames)
            GN_ASSERT(&traceGetComponent, GnError, 128, s_isBlockSubType, (s_empty));
        break;
    case 1:
        table = m_table + m_featureAmount;
        amount = m_nameAmount;
        if (m_subType != XacMultiBlockNames)
            GN_ASSERT(&traceGetComponent, GnError, 133, s_isBlockSubType, (s_empty));
        break;
    case 2:
        table = m_table;
        amount = m_blockAmount;
        if (m_subType != XacMultiLayer1)
            GN_ASSERT(&traceGetComponent, GnError, 138, s_isLayer1SubType, (s_empty));
        break;
    default:
        GN_ASSERT(&traceGetComponent, GnError, 141, s_false, (s_wrongSubType, kind));
        return 0;
    }
    UInt16 first = table[0].m_feature;
    UInt16 last = table[amount - 1].m_feature;
    int index = (feature - first) * amount / (last - first + 1);
    int isOutside = (index >= amount) | (index < 0);
    if (isOutside) {
        GN_ASSERT(&traceGetComponent, GnError, 152, s_false, (s_featureOutOfRange, feature));
        return 0;
    }
    if (table[index].m_feature == feature)
        return table[index].m_data;
    if (table[index].m_feature > feature) {
        while (index > 0) {
            index--;
            if (table[index].m_feature == feature)
                return table[index].m_data;
        }
    } else {
        while (index < amount - 1) {
            index++;
            if (table[index].m_feature == feature)
                return table[index].m_data;
        }
    }
    GN_ASSERT(&traceGetComponent, GnError, 180, s_false, (s_featureNotFound, feature));
    printTable();
    GN_ASSERT(&traceGetComponent, GnError, 182, s_false, (s_empty));
    return 0;
}
