#ifndef CBLOCKITERATOR_H
#define CBLOCKITERATOR_H

#pragma interface

#include "CHBString.h"

class CBlockIterator {
public:
    CBlockIterator(const void *data, unsigned size);
    void set(const void *data, unsigned size) __asm__("FUN_080b6264");
    int readUInt16() __asm__("FUN_080b611c");
    int readUInt24() __asm__("FUN_080b6138");
    unsigned readUInt32() __asm__("FUN_080b615c");
    unsigned long long readUInt64() __asm__("FUN_080b6198");
    void readPackedPoint(int &x, int &y) __asm__("FUN_09250d18");
    void read(void *data, unsigned size) __asm__("FUN_080b626c");
    void readSafe(void *data, unsigned size, unsigned maximumSize) __asm__("FUN_080b62a8");
    void readString(char &type, const char *&text, unsigned &length) __asm__("FUN_080b6370");

    CBlockIterator &operator>>(int &value)
    {
        value = readUInt32();
        return *this;
    }

    CBlockIterator &operator>>(unsigned &value)
    {
        value = readUInt32();
        return *this;
    }

    CBlockIterator &operator>>(unsigned short &value)
    {
        value = readUInt16();
        return *this;
    }

    CBlockIterator &operator+=(unsigned size)
    {
        m_data += size;
        m_size -= size;
        return *this;
    }

    const unsigned char *getData() const { return m_data; }

    unsigned char readUInt8()
    {
        unsigned char value = *m_data++;
        m_size--;
        return value;
    }

    char readChar()
    {
        char value = *m_data++;
        m_size--;
        return value;
    }

    void skip(int size)
    {
        m_size -= size;
        m_data += size;
    }

    void advance(int size)
    {
        m_data += size;
        m_size -= size;
    }

    const unsigned char *m_data;
    unsigned m_size;
};

#endif
