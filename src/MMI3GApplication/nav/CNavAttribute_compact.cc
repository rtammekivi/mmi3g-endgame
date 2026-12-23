/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CNavAttributeList.h"

int CNavAttribute::compact()
{
    if (m_type == Int32) {
        int bits = bitCount(m_int);
        if (bits <= 8) {
            int value = m_int;
            m_type = SByte;
            *(signed char *)&m_int = value;
            return 1;
        }
        if (bits <= 16) {
            int value = m_int;
            m_type = Short;
            *(short *)&m_int = value;
            return 1;
        }
        return 0;
    }
    if (m_type == UInt32) {
        int bits = bitCount(m_word);
        if (bits <= 8) {
            int value = m_int;
            m_type = Byte;
            *(unsigned char *)&m_int = value;
            return 1;
        }
        if (bits <= 16) {
            int value = m_int;
            m_type = Word;
            *(unsigned short *)&m_int = value;
            return 1;
        }
        return 0;
    }
    if (m_type == Int16) {
        if (bitCount((unsigned int)m_short) > 8)
            return 0;
        signed char value = m_short;
        m_type = UByte;
        m_char = value;
        return 1;
    }
    if (m_type != UInt16)
        return 0;
    if (bitCount(m_word) > 8)
        return 0;
    unsigned short value = m_ushort;
    m_type = Byte;
    *(unsigned char *)&m_int = value;
    return 1;
}
