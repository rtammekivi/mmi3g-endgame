/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteStreamC1Ei=0x0807dc60 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN23CPersistencyInterfaceIdC1Eii=0x08084d62 _ZN23CPersistencyInterfaceIdD1Ev=0x08084da2 */
#include "CPersistencyFileIO.h"

extern const char sInvalidOffset[] __asm__("s_0954e0e8");
extern const char sWrongChecksum[] __asm__("s_0954e118");
extern const char sWrongCount[] __asm__("s_0954e138");
extern const char sWrongSetId[] __asm__("s_0954e17c");
extern const char sWrongOffset[] __asm__("s_0954e19c");
extern const char sStreamingFailed[] __asm__("s_0954e1bc");
extern const char sWrongDataChecksum[] __asm__("s_0954e1f4");
extern const char sNoBuffer[] __asm__("s_0954e228");
extern const char sWrongUncheckedCount[] __asm__("s_0954e24c");
extern const char sWrongUncheckedSetId[] __asm__("s_0954e29c");
extern const char sWrongUncheckedOffset[] __asm__("s_0954e2d0");

void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
CHBStream &operator<<(CHBStream &stream, const int &value) __asm__("FUN_0805e9f6");
CHBStream &operator<<(CHBStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CHBStream &operator<<(CHBStream &stream, const CPersistencyDataSetPosition &position) __asm__("FUN_08521fdc");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBInputStream &operator>>(CHBInputStream &stream, CPersistencyDataSetPosition &position) __asm__("FUN_08521ffc");
unsigned char dataSetChecksum(const char *data, int size) __asm__("FUN_08521f3e");

int CPersistencyDataSetIndex::set(const unsigned short &setId, const CPersistencyDataSetPosition &position)
{
    int isKnown = find(setId) != 0;
    (*this)[setId] = position;
    return isKnown ^ 1;
}

int CPersistencyDataSetIndex::size() const
{
    int size = 0;
    for (void *entry = first(); entry; entry = next(entry)) {
        unsigned dataSize = position(entry).m_size + 4;
        size += dataSize;
        int hasChecksum = m_interfaceId == CPersistencyInterfaceId(1, 1);
        if (hasChecksum)
            size++;
    }
    size += 8;
    size += count() * 6;
    int hasChecksum = m_interfaceId == CPersistencyInterfaceId(1, 1);
    if (hasChecksum)
        size++;
    return size;
}

CHBStream &CPersistencyDataSetIndex::write(CHBStream &stream) const
{
    stream << count();
    for (void *entry = first(); entry; entry = next(entry)) {
        stream << setId(entry) << position(entry);
    }
    return stream;
}

CHBInputStream &CPersistencyDataSetIndex::read(CHBInputStream &stream)
{
    unsigned entries = 0;
    CPersistencyDataSetPosition position(m_default);
    clear();
    stream >> entries;
    for (unsigned i = 0; i < entries; i++) {
        unsigned short id;
        stream >> id >> position;
        set(id, position);
    }
    return stream;
}

int CPersistencyDataSetIndex::readChecked(const char *data, unsigned size)
{
    int bytesRead = -1;
    unsigned offset = 0;
    int entries = 0;
    if (data) {
        m_offset = size;
        copyMemory(&offset, data + size - 4, 4);
        if (offset > m_offset - 15) {
            hbSyslog(0, 1, sInvalidOffset, offset);
            return 0;
        }
        const char *start = data + offset;
        int checksum = (unsigned char)data[size - 5];
        if (checksum != dataSetChecksum(start, m_offset - offset - 5)) {
            hbSyslog(0, 1, sWrongChecksum);
            return 0;
        }
        copyMemory(&entries, start, 4);
        if (offset + entries * 6 + 9 != m_offset) {
            hbSyslog(0, 1, sWrongCount, entries, bytesRead);
            return 0;
        }
        bytesRead = entries * 6 + 4;
        CHBByteStream stream(bytesRead);
        if (bytesRead == writeText(stream, start, bytesRead)) {
            read(stream);
            int i = 0;
            int valid = 1;
            for (void *entry = first(); entry; entry = next(entry)) {
                if (setId(entry) > 255) {
                    hbSyslog(0, 1, sWrongSetId, i);
                    valid = 0;
                    break;
                }
                if (position(entry).m_offset > offset - 11) {
                    hbSyslog(0, 1, sWrongOffset, i);
                    valid = 0;
                    break;
                }
                i++;
            }
            if (!valid)
                return 0;
            m_dataSize = 0;
            for (void *entry = first(); entry; entry = next(entry)) {
                unsigned dataOffset = position(entry).m_offset;
                int length = 0;
                const char *content = data + dataOffset;
                copyMemory(&length, content, 4);
                checksum = (unsigned char)content[length + 4];
                if (checksum != dataSetChecksum(content + 4, length)) {
                    hbSyslog(0, 1, sWrongDataChecksum, dataOffset, setId(entry));
                    return 0;
                }
                position(entry).m_size = length;
                m_dataSize += length + 1;
            }
            return 1;
        }
        hbSyslog(0, 1, sStreamingFailed);
        return 0;
    }
    hbSyslog(0, 1, sNoBuffer);
    return 0;
}

int CPersistencyDataSetIndex::readUnchecked(const char *data, unsigned size)
{
    int bytesRead = -1;
    unsigned offset = 0;
    int entries = 0;
    if (data) {
        m_offset = size;
        copyMemory(&offset, data + size - 4, 4);
        if (offset > m_offset - 14) {
            hbSyslog(0, 1, sInvalidOffset, offset);
            return 0;
        }
        const char *start = data + offset;
        copyMemory(&entries, start, 4);
        if (offset + entries * 6 + 8 != m_offset) {
            hbSyslog(0, 1, sWrongUncheckedCount, entries, bytesRead);
            return 0;
        }
        bytesRead = entries * 6 + 4;
        CHBByteStream stream(bytesRead);
        if (bytesRead == writeText(stream, start, bytesRead)) {
            read(stream);
            int i = 0;
            int valid = 1;
            for (void *entry = first(); entry; entry = next(entry)) {
                if (setId(entry) > 255) {
                    hbSyslog(0, 1, sWrongUncheckedSetId, i);
                    valid = 0;
                    break;
                }
                if (position(entry).m_offset > offset - 11) {
                    hbSyslog(0, 1, sWrongUncheckedOffset, i);
                    valid = 0;
                    break;
                }
                i++;
            }
            if (!valid)
                return 0;
            m_dataSize = 0;
            for (void *entry = first(); entry; entry = next(entry)) {
                unsigned dataOffset = position(entry).m_offset;
                int length = 0;
                copyMemory(&length, data + dataOffset, 4);
                position(entry).m_size = length;
                m_dataSize += length;
            }
            return 1;
        }
        hbSyslog(0, 1, sStreamingFailed);
        return 0;
    }
    hbSyslog(0, 1, sNoBuffer);
    return 0;
}

int CPersistencyDataSetIndex::read(const char *data, unsigned size)
{
    int result = 0;
    if (m_interfaceId == CPersistencyInterfaceId(1, 0)) {
        result = readUnchecked(data, size);
    } else {
        int isChecked = m_interfaceId == CPersistencyInterfaceId(1, 1) ||
                        m_interfaceId.isCompatible(CPersistencyInterfaceId(1, 1));
        if (isChecked)
            result = readChecked(data, size);
    }
    return result;
}
