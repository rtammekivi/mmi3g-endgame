/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CGraIZLists.h"

int CGraIZMessageBuffer::reserve(unsigned int size)
{
    unsigned int capacity = m_size;
    int isReserved = 0;
    while (((size > capacity) & (capacity <= 0xffff)) != 0)
        capacity *= 2;
    if (capacity <= 0x10000) {
        delete[] m_data;
        m_data = new char[capacity];
        m_size = m_data ? capacity : 0;
        isReserved = 1;
    }
    return isReserved;
}

int CGraIZMessageBuffer::putShort(int value)
{
    if (m_free < 2)
        return 0;
    m_data[m_position++] = value >> 8;
    m_data[m_position++] = value;
    m_free -= 2;
    return 1;
}

int CGraIZMessageBuffer::putLong(int value)
{
    if (m_free < 4)
        return 0;
    m_data[m_position++] = value >> 24;
    m_data[m_position++] = value >> 16;
    m_data[m_position++] = value >> 8;
    m_data[m_position++] = value;
    m_free -= 4;
    return 1;
}

int CGraIZMessageBuffer::putLongAt(int value, unsigned int position)
{
    if (position >= m_position)
        return 0;
    m_data[position] = value >> 24;
    m_data[position + 1] = value >> 16;
    m_data[position + 2] = value >> 8;
    m_data[position + 3] = value;
    m_free -= 4;
    return 1;
}
