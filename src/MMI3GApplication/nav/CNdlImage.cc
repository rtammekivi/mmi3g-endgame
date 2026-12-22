/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_calcChecksum[] __asm__("s_09425d5c");
extern const char s_checksum[] __asm__("s_09425d70");

struct CNdlConfig {
    int m_values[16];
    unsigned int m_size;
};

extern CNdlConfig ndlConfig __asm__("d_098749e8");

unsigned long calcChecksum(unsigned long start, const void *data, unsigned int size) __asm__("FUN_08e83524");

class CNdlImage {
public:
    unsigned long getChecksum() __asm__("FUN_08236300");

private:
    void *m_vtable;
    int m_size;
    char *m_data;
};

unsigned long CNdlImage::getChecksum()
{
    navTrace(ndlTrace, s_calcChecksum);
    unsigned long checksum = calcChecksum(0, m_data + 380, ndlConfig.m_size / 1024);
    navTrace(ndlTrace, s_checksum, checksum);
    return checksum;
}
