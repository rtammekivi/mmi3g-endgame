/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBLogFuncBase.h"

extern "C" void *memset(void *data, int value, unsigned size);
extern "C" void *memcpy(void *to, const void *from, unsigned size);

static inline int bytesFor(int bits)
{
    return bits / 8 + (bits % 8 ? 1 : 0);
}

static inline int bit(int index)
{
    return 1 << index;
}

CHBParameter *CHBParameterMask::first(CHBParameterList *parameters)
{
    CHBParameter *parameter = 0;
    int index = -1;
    int count = 0;
    const unsigned char *data = m_data;
    if (data) {
        for (;;) {
            unsigned char bits = *data;
            for (int i = 0; i <= 7; i++, count++) {
                if (bit(i) & bits && count < m_size)
                    goto found;
            }
            data++;
        }
found:
        index = count;
    }
    if (index < parameters->count() && index >= 0)
        parameter = parameters->at(index);
    return parameter;
}

int CHBParameterMask::contains(CHBParameter *parameter, CHBParameterList *parameters)
{
    int result = 0;
    int index = parameters->indexOf(parameter);
    int byte = index / 8;
    unsigned char bit = 1 << (index - byte * 8);
    if (index < m_size && m_data)
        result = (m_data[byte] & bit) == bit;
    return result;
}

void CHBParameterMask::clear()
{
    int size = bytesFor(m_size);
    if (m_data)
        memset(m_data, 0, size);
}

int CHBParameterMask::count()
{
    int count = 0;
    int rest = m_size & 7 ? 1 : 0;
    int size = m_size / 8 + rest;
    if (m_data) {
        for (int i = 0; i < size; i++) {
            unsigned char bits = m_data[i];
            for (int bit = 0; bit <= 7; bit++) {
                unsigned char mask = 1 << bit;
                if (mask == (bits & mask))
                    count++;
            }
        }
    }
    return count;
}

void CHBParameterMask::resize(int size, int shrink)
{
    if (size == m_size)
        return;
    int newRest = size % 8;
    int oldRest = m_size % 8;
    int newBytes = size / 8 + (newRest > 0);
    int oldBytes = m_size / 8 + (oldRest > 0);
    if (newBytes > oldBytes) {
        unsigned char *data = new unsigned char[newBytes];
        if (data) {
            memset(data, 0, newBytes);
            if (m_data)
                memcpy(data, m_data, oldBytes);
        }
        delete[] m_data;
        m_data = data;
        m_size = size;
    } else if (shrink) {
        if (size > 0) {
            unsigned char *data = new unsigned char[newBytes];
            if (data) {
                memset(data, 0, newBytes);
                if (m_data)
                    memcpy(data, m_data, newBytes);
            }
            delete[] m_data;
            m_data = data;
            m_size = size;
        } else {
            delete[] m_data;
            m_size = size;
            m_data = 0;
        }
    } else if (size > m_size) {
        m_size = size;
    }
}
