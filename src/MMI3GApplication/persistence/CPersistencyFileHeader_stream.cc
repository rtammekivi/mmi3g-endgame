/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ei=0x0807dc60 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN23CPersistencyInterfaceIdC1Eii=0x08084d62 _ZN23CPersistencyInterfaceIdD1Ev=0x08084da2 */
#include "CPersistencyFileIO.h"

extern const char sMarker[] __asm__("s_0954e03c");
extern const char sHeaderCorrupted[] __asm__("s_0954e040");
extern const char sHeaderFailed[] __asm__("s_0954e058");

void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &text) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned char &value) __asm__("FUN_0805e960");

CHBInputStream &operator>>(CHBInputStream &stream, CPersistencyFileHeader &header)
{
    CHBString text;
    stream >> text;
    CHBStringIterator marker = text.find(sMarker);
    CHBStringIterator last = text.end();
    last.advance(last, -1);
    if (marker == last) {
        header.m_roleName = text.left(marker);
        unsigned char majorVersion = 0;
        unsigned char minorVersion = 0;
        stream >> majorVersion;
        stream >> minorVersion;
        header.m_interfaceId = CPersistencyInterfaceId(majorVersion, minorVersion);
    } else {
        header.m_roleName = text;
        header.m_interfaceId = CPersistencyInterfaceId(0, 0);
    }
    return stream;
}

int CPersistencyFileHeader::read(const char *data, unsigned size)
{
    int result = 0;
    int valid = size && data;
    if (valid) {
        CHBByteStream stream(size > 500 ? 500 : size);
        unsigned capacity = stream.capacity();
        if (capacity == writeText(stream, data, capacity)) {
            unsigned length = 0;
            copyMemory(&length, data, 4);
            unsigned last = length + 3;
            if (last < stream.available() && data[last] == '$') {
                stream >> *this;
                result = 1;
            } else {
                hbSyslog(0, 1, sHeaderCorrupted);
            }
        } else {
            hbSyslog(0, 2, sHeaderFailed);
        }
    }
    return result;
}
