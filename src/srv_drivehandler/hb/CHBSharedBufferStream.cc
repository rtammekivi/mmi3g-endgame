/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringD1Ev=0x0804fd4c _Znaj=0x080550c8 _ZN16CHBBufferPointerC1ERKS_=0x080541b8 _ZN16CHBBufferPointerD1Ev=0x08054194 */
#pragma interface
#define CHBSTRING_IMPL
#include "CHBString.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

extern const char byteStreamFile[] __asm__("s_08077024");

class CHBBuffer {
public:
    virtual ~CHBBuffer();
    virtual void destroy();
    static CHBBuffer *allocate(unsigned size) __asm__("FUN_08054484");
    void retain() __asm__("FUN_08054124");
    void release() __asm__("FUN_0805413c");
    unsigned owners() const __asm__("FUN_08054114");

    int m_owners;
    unsigned char m_data[1];
};

class CHBBufferPointer {
public:
    CHBBufferPointer(const CHBBufferPointer &other);
    ~CHBBufferPointer();
    CHBBufferPointer &operator=(CHBBuffer *buffer) __asm__("FUN_080543b0");
    CHBBuffer *operator->() const { return m_buffer; }
    operator CHBBuffer *() const { return m_buffer; }

private:
    CHBBuffer *m_buffer;
};

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int hasData(int timeout);
    virtual void vf12();
    virtual void vf16();
    virtual int read(void *data, unsigned size);
};

class CHBMemoryStream {
public:
    unsigned read(void *to, unsigned size) __asm__("FUN_08054318");
    unsigned write(const void *from, unsigned size) __asm__("FUN_080545f0");
    void append(CHBInputStream &stream, unsigned size) __asm__("FUN_08054584");
    CHBString readString();
    void reserve(unsigned capacity, bool shared) __asm__("FUN_080544bc");

private:
    int m_0[2];
    CHBBufferPointer m_buffer;
    unsigned m_capacity;
    unsigned m_size;
    unsigned m_position;
};

unsigned CHBMemoryStream::read(void *to, unsigned size)
{
    unsigned count = 0;
    if (size) {
        if (!to) {
            hbAssertFailed(123, byteStreamFile);
        } else if (m_buffer) {
            if (m_position + size <= m_size) {
                count = size;
                memcpy(to, &m_buffer->m_data[m_position], size);
            } else {
                if (m_size > m_position) {
                    count = m_size - m_position;
                    memcpy(to, &m_buffer->m_data[m_position], count);
                }
                memset((char *)to + count, 0, size - count);
            }
            m_position += count;
        }
    }
    return count;
}

void CHBMemoryStream::reserve(unsigned capacity, bool shared)
{
    if (m_capacity < capacity || shared) {
        CHBBufferPointer old(m_buffer);
        m_buffer = CHBBuffer::allocate(capacity);
        if (!m_buffer) {
            hbAssertFailed(181, byteStreamFile);
        } else {
            if (m_capacity < capacity) {
                memset(&m_buffer->m_data[m_capacity], 0, capacity - m_capacity);
                if (old && m_capacity)
                    memcpy(m_buffer->m_data, old->m_data, m_capacity);
            } else if (old && capacity) {
                memcpy(m_buffer->m_data, old->m_data, capacity);
            }
            m_capacity = capacity;
        }
    }
}

unsigned CHBMemoryStream::write(const void *from, unsigned size)
{
    unsigned count = 0;
    if (size) {
        if (!from) {
            hbAssertFailed(103, byteStreamFile);
        } else {
            reserve(m_size + size, m_buffer->owners() > 1);
            if (!m_buffer) {
                hbAssertFailed(106, byteStreamFile);
            } else {
                memcpy(&m_buffer->m_data[m_size], from, size);
                m_size += size;
                count = size;
            }
        }
    }
    return count;
}

CHBString CHBMemoryStream::readString()
{
    CHBString text;
    if (m_position > m_size)
        hbAssertFailed(231, byteStreamFile);
    if (m_buffer && m_position < m_size) {
        char *first = (char *)&m_buffer->m_data[m_position];
        const char *last = (const char *)&m_buffer->m_data[m_size];
        unsigned size = m_size - m_position;
        char *end = first;
        while (end != last && *end)
            ++end;
        if (end == last) {
            if (m_capacity > m_size) {
                *end = 0;
                text = CHBString(first);
            } else {
                char *copy = new char[size + 1];
                memcpy(copy, first, size);
                copy[size] = 0;
                text = CHBString(copy);
                delete[] copy;
            }
            m_position = text.size() + m_position;
        } else {
            unsigned length = end - first + 1;
            text = CHBString(first);
            unsigned read = text.size() + 1;
            if (read < length)
                read = text.size();
            m_position += read;
        }
    }
    if (m_position > m_size)
        hbAssertFailed(303, byteStreamFile);
    return text;
}
