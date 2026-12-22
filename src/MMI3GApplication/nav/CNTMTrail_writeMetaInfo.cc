/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: write=0x0804a72c close=0x0804d12c */
#include "CNTMTrail.h"

extern "C" int write(int file, const void *data, unsigned size);
extern "C" int close(int file);
extern const char s_metaInfo[] __asm__("s_0941daa8");

int CNTMTrail::writeMetaInfo(const CTrailMetaInfo &info)
{
    if (!m_id)
        return 0;
    if (m_mutex.acquire() != 0)
        return 0;
    int file = openFile(s_metaInfo, 0x311);
    bool written = false;
    if (file >= 0) {
        unsigned short size = info.data()->m_size;
        written = size == write(file, info.data()->m_data, size);
        close(file);
    }
    if (m_mutex.release() != 0)
        written = false;
    return written;
}
