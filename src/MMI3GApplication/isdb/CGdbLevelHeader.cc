/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e __udivsi3_i4=0x0804a33c abs=0x0804cdac */
#include "CGdb.h"
#include "CBlockIterator.h"
#include "CDataBuffer.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceReadLevelHeader __asm__("d_0981fb18");
extern const char s_empty[] __asm__("s_0981f3fc");
extern const char s_false[] __asm__("s_0981f570");
extern const char s_outOfHeapMemory[] __asm__("s_0981f578");
extern const char s_levelHeaderNotNull[] __asm__("s_0981f58c");

int absolute(int value) __asm__("abs");

enum { ReadOk, ReadFailed, ReadInvalid, ReadNoMemory = 4 };
enum { ChunkSize = 64000, MaximumParameters = 213, MaximumValues = 16 };

static inline int getParameterMaximum() { return MaximumParameters; }

static inline int isZero(unsigned value) { return value == 0; }

static inline int isLevelAbove(int value, int maximum) { return value > maximum; }

static inline int isAbove(unsigned value, unsigned maximum) { return value > maximum; }

static inline int isOutsideTile(unsigned size) { return size == 0 || size > 0x40000000; }

static inline unsigned getClusterAmount(unsigned length, unsigned size)
{
    unsigned last = length - 1;
    return size ? last / size + 1 : length;
}

int CGdb::readLevelHeader(const int level, const int offset, const int size)
{
    CGnTraceScope trace(&traceReadLevelHeader);
    unsigned i;
    if (offset == 0) {
        CGdbLevel *header = CGdbLevel::create(this, 0);
        header->addReference();
        m_levels[level] = header;
        header->m_number = level;
        header->m_tileWidth = 1;
        header->m_tileHeight = 1;
        header->m_clusterWidthShift = 0;
        header->m_clusterHeightShift = 0;
        header->m_clusterColumns = 0;
        header->m_headerOffset = offset;
        header->m_headerSize = size;
        header->m_clusterRows = 0;
        header->m_minimumLevel = 0;
        header->m_resolution = 7;
        header->m_isExtended = 0;
        header->m_parameterAmount = 0;
        for (i = 0; i < MaximumValues; i++)
            header->m_values[i] = 0;
        for (i = 0; i < getParameterMaximum(); i++)
            header->m_parameters[i] = 0;
        return ReadOk;
    }
    if (size < 20 || size > 1000000)
        return ReadInvalid;
    CDataBuffer buffer(0);
    unsigned tileWidth;
    unsigned tileHeight;
    unsigned widthShift;
    unsigned heightShift;
    int reserved;
    unsigned scale;
    unsigned minimumLevel = 0;
    int resolution = 0;
    int isExtended = 0;
    int parameters[MaximumParameters];
    unsigned values[MaximumValues];
    for (i = 0; i < getParameterMaximum(); i++)
        parameters[i] = 0;
    for (i = 0; i < MaximumValues; i++)
        values[i] = 0;
    switch (level) {
    case 0:
        resolution = 7;
        break;
    case 1:
        resolution = 3;
        break;
    case 2:
        resolution = 2;
        break;
    case 3:
        resolution = 1;
        break;
    case 4:
        resolution = 0;
        break;
    }
    if (!buffer.allocate(size))
        return ReadNoMemory;
    char *data = buffer.getData();
    int remaining = size;
    int position = offset;
    while (remaining > ChunkSize) {
        if (!read(position, data, ChunkSize))
            return ReadFailed;
        remaining -= ChunkSize;
        position += ChunkSize;
        data += ChunkSize;
    }
    if (!read(position, data, remaining))
        return ReadFailed;
    CBlockIterator iterator(buffer.getData(), 0);
    tileWidth = iterator.readUInt32();
    tileHeight = iterator.readUInt32();
    widthShift = iterator.readUInt8();
    heightShift = iterator.readUInt8();
    reserved = iterator.readUInt32();
    scale = iterator.readUInt32();
    if ((isOutsideTile(tileWidth) | isZero(tileHeight)) || (isAbove(tileHeight, 0x40000000) | isAbove(widthShift, 31)) || heightShift > 31)
        return ReadInvalid;
    if (m_904 > 28) {
        for (unsigned value = 0; value < MaximumValues; value++)
            values[value] = iterator.readUInt32();
    }
    if (m_904 > 24) {
        minimumLevel = iterator.readUInt8();
        resolution = (char)iterator.readUInt8();
        if ((isAbove(minimumLevel, 31) | isLevelAbove(resolution, 8)) || resolution < -1)
            return ReadInvalid;
    }
    if (m_904 > 25)
        isExtended = iterator.readChar() != 0;
    int parameterAmount;
    if (m_904 > 26) {
        parameterAmount = (short)iterator.readUInt16();
        if ((unsigned)parameterAmount > 1000)
            return ReadInvalid;
        for (int parameter = 0; parameter < parameterAmount; parameter++) {
            int value = iterator.readUInt32();
            if (parameter < getParameterMaximum())
                parameters[parameter] = value;
        }
        if (parameterAmount > getParameterMaximum())
            parameterAmount = MaximumParameters;
    } else {
        parameterAmount = MaximumParameters;
        for (unsigned parameter = 0; parameter < getParameterMaximum(); parameter++)
            parameters[parameter] = 1;
    }
    unsigned clusterAmount = iterator.readUInt32();
    unsigned clusterWidth = tileWidth << widthShift;
    unsigned clusterHeight = tileHeight << heightShift;
    unsigned width = absolute(m_right - m_left);
    unsigned height = absolute(m_top - m_bottom);
    unsigned short columns = getClusterAmount(width, clusterWidth);
    unsigned short rows = getClusterAmount(height, clusterHeight);
    if (clusterAmount > 100000 || columns * rows != clusterAmount) {
        GN_ASSERT(&traceReadLevelHeader, GnError, 852, s_false, (s_empty));
        return ReadInvalid;
    }
    CGdbLevel *header = CGdbLevel::create(this, clusterAmount);
    if (!header) {
        GN_ASSERT(&traceReadLevelHeader, GnError, 860, s_levelHeaderNotNull, (s_outOfHeapMemory));
        return ReadNoMemory;
    }
    header->addReference();
    m_levels[level] = header;
    header->m_number = level;
    header->m_tileWidth = tileWidth;
    header->m_tileHeight = tileHeight;
    header->m_clusterWidthShift = widthShift;
    header->m_clusterHeightShift = heightShift;
    header->m_48 = reserved;
    header->m_scale = scale;
    header->m_clusterColumns = columns;
    header->m_headerOffset = offset;
    header->m_headerSize = size;
    header->m_clusterRows = rows;
    header->m_minimumLevel = minimumLevel;
    header->m_resolution = resolution;
    header->m_isExtended = isExtended;
    header->m_parameterAmount = parameterAmount;
    for (i = 0; i < MaximumValues; i++)
        header->m_values[i] = values[i];
    for (i = 0; i < getParameterMaximum(); i++)
        header->m_parameters[i] = parameters[i];
    for (i = 0; i < clusterAmount; i++) {
        unsigned clusterOffset = iterator.readUInt32();
        int clusterSize = iterator.readUInt16();
        header->setClusterBlock(i, clusterOffset, clusterSize);
    }
    for (i = 0; i < clusterAmount; i++) {
        int first = iterator.readUInt16();
        int second = iterator.readUInt16();
        header->setClusterSizes(i, first, second);
    }
    return ReadOk;
}
