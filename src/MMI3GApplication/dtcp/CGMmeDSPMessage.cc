/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGMmeDSPMessage.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *memcpy(void *to, const void *from, unsigned size);

extern const char sCGMmeDSPMessageCpp[] __asm__("s_09972924");

void CGMmeDSPMessage::setData(const void *data, int size)
{
    if ((unsigned)size > MaxDataSize) {
        hbAssertFailed(44, sCGMmeDSPMessageCpp);
        return;
    }
    if (!data) {
        hbAssertFailed(45, sCGMmeDSPMessageCpp);
        return;
    }
    memcpy(m_data, data, size);
    m_dataSize = size;
    m_words = ((unsigned)(size + 3) >> 2) + HeaderWords;
    for (int i = size; i < m_words * 4 - 12; i = (unsigned char)(i + 1))
        m_data[i] = 0;
}

void CGMmeDSPMessage::appendChecksum()
{
    int checksum = 0;
    int *payload = m_payload;
    signed char i = 0;
    while (i < m_words)
        checksum += payload[i++];
    payload[i] = checksum;
    m_words++;
}
