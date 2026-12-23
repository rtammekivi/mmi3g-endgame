/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGArrayReader.h"

void hbAssert(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_cgArrayReaderCpp[] __asm__("s_09833598");

unsigned short CGArrayReader::readUnsignedShort()
{
    if (m_position + 2 <= m_size) {
        int high = next();
        int low = next();
        return high << 8 | low;
    }
    hbAssert(55, s_cgArrayReaderCpp);
    return 0;
}

short CGArrayReader::readShort()
{
    if (m_position + 2 <= m_size) {
        int high = next();
        int low = next();
        return high << 8 | low;
    }
    hbAssert(69, s_cgArrayReaderCpp);
    return 0;
}

unsigned CGArrayReader::readUnsigned()
{
    if (m_position + 4 <= m_size) {
        int first = next();
        int second = next();
        int third = next();
        int fourth = next();
        return ((first << 8 | second) << 8 | third) << 8 | fourth;
    }
    hbAssert(83, s_cgArrayReaderCpp);
    return 0;
}

int CGArrayReader::readInt()
{
    if (m_position + 4 <= m_size) {
        int first = next();
        int second = next();
        int third = next();
        int fourth = next();
        return ((first << 8 | second) << 8 | third) << 8 | fourth;
    }
    hbAssert(99, s_cgArrayReaderCpp);
    return 0;
}
