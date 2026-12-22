/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamC1Ei=0x0807dc60 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN23CPersistencyInterfaceIdC1Eii=0x08084d62 _ZN23CPersistencyInterfaceIdD1Ev=0x08084da2 _ZN27CPersistencyDataSetPositionC1Ejj=0x08521fac */
#include "CPersistencyFileIO.h"

extern const char sSourceFile[] __asm__("s_0954e304");
extern const char sInvalidLength[] __asm__("s_0954e320");
extern const char sConversionFailed[] __asm__("s_0954e374");

void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CHBStream &operator<<(CHBStream &stream, const unsigned &value) __asm__("FUN_0805e9f6");
CHBStream &operator<<(CHBStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CHBStream &operator<<(CHBStream &stream, const CHBByteStream &data) __asm__("FUN_0807d92c");
unsigned char dataSetChecksum(const CHBByteStream &data) __asm__("FUN_08521f84");

int CPersistencyDataSetStreams::size() const
{
    int size = 0;
    for (void *entry = first(); entry; entry = next(entry)) {
        size += stream(entry).size() + 4;
        if (m_interfaceId == CPersistencyInterfaceId(1, 1))
            size++;
    }
    size += 8;
    size += m_index.count() * 6;
    return size;
}

CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSetStreams &streams)
{
    CHBByteStream buffer;
    unsigned written = 0;
    unsigned offset;
    unsigned before;
    offset = streams.m_index.offset();
    for (void *entry = streams.first(); entry; entry = streams.next(entry)) {
        unsigned short id = streams.setId(entry);
        buffer = streams.stream(entry);
        const_cast<CPersistencyDataSetIndex &>(streams.m_index).set(id, CPersistencyDataSetPosition(offset + written, buffer.size()));
        CHBByteStream &target = static_cast<CHBByteStream &>(stream);
        before = target.size();
        stream << buffer;
        if (streams.m_interfaceId == CPersistencyInterfaceId(1, 1)) {
            stream << dataSetChecksum(buffer);
        }
        written += target.size() - before;
    }
    buffer.clear();
    streams.m_index.write(buffer);
    if (streams.m_interfaceId == CPersistencyInterfaceId(1, 1)) {
        buffer << dataSetChecksum(buffer);
    }
    buffer << offset + written;
    const unsigned char *data = buffer.data();
    stream.write(data, buffer.size());
    return stream;
}

int CPersistencyDataSetStreams::read(const char *data, unsigned size)
{
    if (m_index.read(data, size)) {
        void *entry = m_index.first();
        if (data) {
            while (entry) {
                unsigned short id = m_index.setId(entry);
                unsigned offset = m_index.position(entry).m_offset;
                if (offset >= size)
                    hbAssertFailed(783, sSourceFile);
                const char *content = data + offset;
                int length;
                copyMemory(&length, content, 4);
                if (offset + length > m_index.offset()) {
                    hbSyslog(0, 1, sInvalidLength, id, offset);
                    return 0;
                }
                CHBByteStream stream(length);
                if (length != writeText(stream, content + 4, length)) {
                    hbSyslog(0, 2, sConversionFailed, id);
                    return 0;
                }
                replace(id, stream);
                entry = m_index.next(entry);
            }
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}
