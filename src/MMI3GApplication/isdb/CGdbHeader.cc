/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN11CHeapObjectC1EhP22CHeapObjectBasePointer=0x080b6a9c */
#include "CGdb.h"
#include "CBlockIterator.h"
#include "CDataBuffer.h"
#include "CGnTrace.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern const CGnTraceContext traceReadHeader __asm__("d_0981fb3c");
extern const char s_gdbReadHeader[] __asm__("s_0981f64c");
extern const char s_idVersion[] __asm__("s_0981f65c");
extern const char s_rectangle[] __asm__("s_0981f670");
extern const char s_levels[] __asm__("s_0981f690");
extern const char s_xacName[] __asm__("s_0981f69c");

enum { ReadOk, ReadFailed, ReadInvalid, ReadNoMemory = 4 };

static inline int isAbove(int value, int maximum)
{
    return value > maximum;
}

static inline int isAtMost(unsigned value, unsigned maximum)
{
    return value <= maximum;
}

static inline void *getMemory(const CHeapObjectPointer &pointer)
{
    return pointer.m_object + 1;
}

int CGdb::readHeader()
{
    CGnTraceScope trace(&traceReadHeader);
    GN_TRACE(&traceReadHeader, GnInfo, (s_gdbReadHeader));
    int result = readPrelude(&m_904, (unsigned *)&m_databaseId, &m_headerOffset, &m_headerSize);
    if (result != ReadOk)
        return result;
    GN_TRACE(&traceReadHeader, GnInfo, (s_idVersion, m_databaseId, m_904));
    int level = 0;
    int offsets[MaximumLevelAmount];
    int sizes[MaximumLevelAmount];
    int refTableOffset;
    int refTableSize;
    int refTableAmount;
    int blobOffset = 0;
    int externalBlobOffset = 0;
    int blobSize = 0;
    int blobAmount = 0;
    m_1608 = 0;
    m_flags = 0;
    m_externalClusterAmount = 0;
    CDataBuffer buffer(0);
    if (!buffer.allocate(m_headerSize))
        return ReadNoMemory;
    if (!read(m_headerOffset, buffer.getData(), m_headerSize))
        return ReadFailed;
    CBlockIterator iterator(buffer.getData(), 0);
    const unsigned char *end = (const unsigned char *)buffer.getData() + m_headerSize;
    m_left = iterator.readUInt32();
    m_bottom = iterator.readUInt32();
    m_right = iterator.readUInt32();
    m_top = iterator.readUInt32();
    GN_TRACE(&traceReadHeader, GnInfo, (s_rectangle, m_left, m_bottom, m_right, m_top));
    CGnTraceNull debug;
    m_levelAmount = iterator.readUInt8();
    m_1584 = iterator.readUInt32();
    m_1588 = iterator.readUInt32();
    if (m_levelAmount < 1 || m_levelAmount > MaximumLevelAmount)
        return ReadInvalid;
    GN_TRACE(&traceReadHeader, GnInfo, (s_levels, m_levelAmount));
    for (level = 0; level < MaximumLevelAmount; level++) {
        offsets[level] = iterator.readUInt32();
        if (m_904 > 33)
            sizes[level] = iterator.readUInt32();
        else
            sizes[level] = iterator.readUInt16();
    }
    m_1592 = iterator.readUInt16();
    iterator.read(m_name, sizeof(m_name));
    iterator.read(m_description, sizeof(m_description));
    GN_TRACE(&traceReadHeader, GnInfo, (s_xacName, m_description, m_name));
    CGnTraceNull debug2;
    refTableAmount = iterator.readUInt16();
    refTableOffset = iterator.readUInt32();
    if (m_904 > 21)
        refTableSize = iterator.readUInt32();
    else
        refTableSize = iterator.readUInt16();
    if (m_904 > 31) {
        blobOffset = iterator.readUInt32();
        externalBlobOffset = iterator.readUInt32();
        blobSize = iterator.readUInt32();
        blobAmount = iterator.readUInt32();
    }
    int remaining = end - iterator.m_data;
    if (isAbove(m_904, 33) | isAbove(remaining, 15)) {
        remaining -= 16;
        iterator.readUInt32();
        iterator.readUInt32();
        iterator.readUInt32();
        iterator.readUInt32();
        if (isAbove(m_904, 33) | isAbove(remaining, 1)) {
            remaining -= 2;
            m_1608 = (short)iterator.readUInt16() != 0;
            if (remaining > 3) {
                remaining -= 4;
                m_flags = iterator.readUInt32();
                if (isAbove(m_904, 34) & isAbove(remaining, 1)) {
                    int amount = iterator.readUInt8();
                    m_externalClusterAmount = amount;
                    int index;
                    for (index = 0; index < amount; index++) {
                        int cluster = iterator.readUInt32();
                        if (index < 64)
                            m_externalClusters[index] = cluster;
                    }
                    for (; index < 64; index++)
                        m_externalClusters[index] = 0;
                    remaining -= m_externalClusterAmount * 4 + 2;
                }
            }
        }
    }
    if (isAbove(m_904, 49) & isAbove(remaining, 3)) {
        int size = iterator.readUInt32();
        int left = size;
        const unsigned char *data = iterator.m_data;
        unsigned short amount = 0;
        while (left > 1) {
            left -= 2;
            int length = iterator.readUInt16();
            left -= length;
            iterator.advance(length);
            amount++;
        }
        if (left)
            return ReadInvalid;
        remaining -= size + 4;
        m_attributes.set(new (m_management, size) CHeapObject(48, 0));
        if (m_attributes.isValid()) {
            m_attributesSize = size;
            m_attributeAmount = amount;
            memcpy(getMemory(m_attributes), data, size);
        }
    }
    m_1594 = 0;
    if ((isAbove(m_904, 50) | isAtMost(m_904 - 38, 11)) && remaining > 1)
        m_1594 = iterator.readUInt16();
    for (level = 0; level < m_levelAmount; level++) {
        int result = readLevelHeader((unsigned short)level, offsets[level], sizes[level]);
        if (result != ReadOk)
            return result;
    }
    m_levelZeroClusters = m_levels[0]->m_parameterAmount;
    for (level = 0; level < m_levels[0]->m_parameterAmount; level++)
        m_header[level] = m_levels[0]->m_parameters[level];
    result = readReferenceIndex(refTableAmount, refTableOffset, refTableSize);
    if (result != ReadOk)
        return result;
    if (blobAmount > 0) {
        result = readBlobTable(blobAmount, blobOffset, externalBlobOffset, blobSize);
        if (result != ReadOk)
            return result;
    }
    buffer.clear();
    return ReadOk;
}
