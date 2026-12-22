/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN22CPersistencyFileHeaderC1Ev=0x08518d78 _ZN22CPersistencyFileHeaderD1Ev=0x08518dc8 _ZN26CPersistencyDataSetStreamsC1ERK23CPersistencyInterfaceId=0x0851aa28 _ZN26CPersistencyDataSetStreamsD1Ev=0x0851a650 _ZN23CPersistencyInterfaceIdC1ERKS_=0x08084d7e _ZN23CPersistencyInterfaceIdD1Ev=0x08084da2 _ZN24CPersistencyDataSetIndexC1ERK23CPersistencyInterfaceId=0x0851a9e4 _ZN24CPersistencyDataSetIndexD1Ev=0x0851a628 _ZN21CPersistencyStreamMapC1ERK13CHBByteStream=0x0851a548 */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CPersistencyInterfaceId sInterfaceId __asm__("d_09cdf5d0");
extern const char sHeaderFailed[] __asm__("s_0954c150");
extern const char sDataSetsFailed[] __asm__("s_0954c184");

CHBStream &operator<<(CHBStream &stream, const CPersistencyFileHeader &header) __asm__("FUN_08522038");
CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSetStreams &streams) __asm__("FUN_085225c0");

CPersistencyDataSetStreams::CPersistencyDataSetStreams(const CPersistencyInterfaceId &interfaceId)
    : m_streams(CHBByteStream()), m_index(interfaceId), m_interfaceId(interfaceId)
{
}

CPersistencyDataSetIndex &CPersistencyDataSetIndex::operator=(const CPersistencyDataSetIndex &index)
{
    assignPositions(index);
    m_offset = index.m_offset;
    m_84 = index.m_84;
    m_interfaceId = index.m_interfaceId;
    return *this;
}

int CPersistencyDataSetStreams::add(unsigned short setId, const CHBByteStream &stream)
{
    if (m_index.contains(setId))
        m_index[setId].m_size = stream.available();
    return replace(setId, stream);
}

CHBByteStream CPersistencyFileIO::getStreamFromFile(const CPersistencyDataSetStreams *changes)
{
    CHBTrace trace(&tiFileIO);
    CHBByteStream stream;
    CPersistencyFileHeader header;
    if (!header.read(m_buffer.m_data, m_buffer.m_size)) {
        trace.error(sHeaderFailed);
        return stream;
    }
    CPersistencyInterfaceId interfaceId(header.interfaceId());
    header.setInterfaceId(sInterfaceId);
    stream << header;
    CPersistencyDataSetStreams streams(interfaceId);
    if (!streams.read(m_buffer.m_data, m_buffer.m_size)) {
        trace.error(sDataSetsFailed);
        stream.clear();
        return stream;
    }
    streams.setInterfaceId(sInterfaceId);
    if (changes) {
        void *entry = changes->first();
        CHBByteStream part;
        while (entry) {
            unsigned short id = changes->setId(entry);
            part = changes->stream(entry);
            entry = changes->next(entry);
            streams.add(id, part);
        }
    }
    CPersistencyDataSetIndex index(sInterfaceId);
    index.setOffset(stream.size());
    streams.setIndex(index);
    stream << streams;
    return stream;
}
