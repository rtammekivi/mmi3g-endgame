/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: snprintf=0x080492f0 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

extern const char s_short[] __asm__("s_09918400");
extern const char s_long[] __asm__("s_09918408");
extern const char s_byte[] __asm__("s_09918410");
extern const char s_save[] __asm__("s_09918418");
extern const char s_readUnknown[] __asm__("s_09918424");
extern const char s_readByte[] __asm__("s_09918434");
extern const char s_readShort[] __asm__("s_09918448");
extern const char s_readLong[] __asm__("s_0991845c");

extern "C" int snprintf(char *text, unsigned size, const char *format, ...);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
void swapShort(UInt16 *value) __asm__("FUN_08e7d100");
void swapLong(UInt32 *value) __asm__("FUN_08e7d124");
UInt32 readLittleLong(const char *data) __asm__("FUN_08e7d15c");
UInt16 readLittleShort(const char *data) __asm__("FUN_08e7d17c");
UInt32 getChecksum(const char *data, UInt32 size, int isSwapped) __asm__("FUN_093814a8");
int initScale(CISPosGeo *position) __asm__("FUN_0827c314");

int CISPosWriter::writeBytes(const void *data, int size)
{
    char text[100];
    if (!m_isValid || (!data || (!m_length || !m_data)))
        return 0;
    if (*m_length + size > m_size) {
        m_isValid = 0;
        return 0;
    }
    switch (size) {
    case 2:
        snprintf(text, sizeof(text), s_short, *static_cast<const UInt16 *>(data));
        break;
    case 4:
        snprintf(text, sizeof(text), s_long, *static_cast<const long *>(data));
        break;
    default: {
        int length = 0;
        for (int i = 0; i < size; i++)
            length += snprintf(text + length, sizeof(text) - length, s_byte, static_cast<const UInt8 *>(data)[i]);
        break;
    }
    }
    navTrace(&posInfoTrace, s_save, size, text);
    memcpy(m_data + *m_length, data, size);
    *m_length += size;
    return 1;
}

void CISPosReader::open(char *data, UInt32 size)
{
    m_data = data;
    m_size = 0;
    m_position = 8;
    m_isValid = 0;
    m_isSwapped = 0;
    if (!data)
        return;
    UInt32 checksum = readLittleLong(m_data);
    m_size = readLittleLong(m_data + 4);
    if (m_size > 4 && m_size <= size) {
        if (checksum == getChecksum(m_data + 4, m_size - 4, m_isSwapped))
            m_isValid = 1;
    }
    if (!m_isValid) {
        m_isSwapped ^= 1;
        checksum = readLittleLong(m_data);
        m_size = readLittleLong(m_data + 4);
        if (m_isSwapped) {
            swapLong(&checksum);
            swapLong(&m_size);
        }
        if (m_size > 4 && m_size <= size) {
            if (checksum == getChecksum(m_data + 4, m_size - 4, m_isSwapped))
                m_isValid = 1;
        }
    }
    if (m_size < 4)
        m_size = 4;
}

int CISPosReader::readValue(int size)
{
    const char *data = next(size);
    if (!data)
        return 0;
    switch (size) {
    default:
        navTrace(&posInfoTrace, s_readUnknown, size);
        return 0;
    case 1:
        navTrace(&posInfoTrace, s_readByte, 1, *reinterpret_cast<const UInt8 *>(data));
        return *reinterpret_cast<const UInt8 *>(data);
    case 2: {
        UInt16 value = readLittleShort(data);
        if (m_isSwapped)
            swapShort(&value);
        navTrace(&posInfoTrace, s_readShort, 2, value);
        return value;
    }
    case 4: {
        UInt32 value = readLittleLong(data);
        if (m_isSwapped)
            swapLong(&value);
        navTrace(&posInfoTrace, s_readLong, 4, value);
        return value;
    }
    }
}

void CISPosReader::readPosition(CISPosGeo *position)
{
    readLong(position->m_x);
    readLong(position->m_y);
    position->m_scale = 0;
    position->m_heading = 0;
    initScale(position);
    if (getPosition()->m_isOldStorage) {
        char value;
        for (int i = 4; i-- > 0;)
            readByte(value);
    }
}
