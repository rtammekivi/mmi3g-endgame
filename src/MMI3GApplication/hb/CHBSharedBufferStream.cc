/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringC1Ev=0x08077ff8 _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN16CHBBufferPointerC1ERKS_=0x0807d3e0 _ZN16CHBBufferPointerD1Ev=0x0807d3bc memcpy=0x08049910 memset=0x0804b7cc memcmp=0x0804b44c */
#pragma interface
#define CHBSTRING_IMPL
#include "CHBString.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int memcmp(const void *a, const void *b, unsigned size);
void *operator new[](__SIZE_TYPE__ size);
void operator delete[](void *p);
int hbAtomicSubtract(int *value, int n) __asm__("FUN_0804aac8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbFormat(CHBString &text, const char *format, ...) __asm__("FUN_080786c8");
void hbGrow(CHBString &text, int keep, unsigned capacity) __asm__("FUN_08077a18");

extern const char byteStreamFile[] __asm__("s_093d5914");
extern const char byteFormat[] __asm__("s_093d5928");

class CHBBuffer {
public:
    virtual ~CHBBuffer();
    virtual void destroy();
    static CHBBuffer *allocate(unsigned size) __asm__("FUN_0807d9f4");
    void retain() __asm__("FUN_0807d34c");
    void release() __asm__("FUN_0807d364");
    unsigned owners() const __asm__("FUN_0807d33c");

    int m_owners;
    unsigned char m_data[1];
};

class CHBBufferPointer {
public:
    CHBBufferPointer(const CHBBufferPointer &other);
    ~CHBBufferPointer();
    CHBBufferPointer &operator=(CHBBuffer *buffer) __asm__("FUN_0807d670");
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
    CHBMemoryStream &operator=(const CHBMemoryStream &other) __asm__("FUN_0807d6b4");
    bool operator==(const CHBMemoryStream &other) const __asm__("FUN_0807d8e4");
    CHBString &toHex(CHBString &text) const __asm__("FUN_0807d6fc");
    unsigned read(void *to, unsigned size) __asm__("FUN_0807d5d8");
    unsigned write(const void *from, unsigned size) __asm__("FUN_0807dbd0");
    void append(CHBInputStream &stream, unsigned size) __asm__("FUN_0807db64");
    CHBString readString() __asm__("FUN_0807d790");
    void reserve(unsigned capacity, bool shared) __asm__("FUN_0807da2c");

private:
    int m_0[2];
    CHBBufferPointer m_buffer;
    unsigned m_capacity;
    unsigned m_size;
    unsigned m_position;
};

void CHBBuffer::release()
{
    bool shared = hbAtomicSubtract(&m_owners, 1) != 1;
    if (!shared)
        destroy();
}

CHBBufferPointer::CHBBufferPointer(const CHBBufferPointer &other) : m_buffer(other.m_buffer)
{
    if (m_buffer)
        m_buffer->retain();
}

CHBBufferPointer &CHBBufferPointer::operator=(CHBBuffer *buffer)
{
    if (m_buffer != buffer) {
        if (m_buffer)
            m_buffer->release();
        m_buffer = buffer;
        if (buffer)
            buffer->retain();
    }
    return *this;
}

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

CHBMemoryStream &CHBMemoryStream::operator=(const CHBMemoryStream &other)
{
    if (this != &other) {
        if (other.m_size) {
            if (m_buffer != other.m_buffer)
                m_buffer = (CHBBuffer *)other.m_buffer;
            m_capacity = other.m_capacity;
        }
        m_size = other.m_size;
        m_position = 0;
    }
    return *this;
}

CHBString &CHBMemoryStream::toHex(CHBString &text) const
{
    if (m_buffer) {
        unsigned capacity = *(const unsigned *)(*(const char *const *)&text + 4);
        if (capacity < m_size * 3 + capacity)
            hbGrow(text, 1, m_size * 3 + capacity);
        CHBString byte(4u);
        for (unsigned i = 0; i < m_size; i++) {
            hbFormat(byte, byteFormat, m_buffer->m_data[i]);
            text.append(byte);
        }
    }
    return text;
}

bool CHBMemoryStream::operator==(const CHBMemoryStream &other) const
{
    bool equal = true;
    if (this != &other && m_buffer != other.m_buffer) {
        equal = other.m_size == m_size;
        if (equal && other.m_size && m_buffer && other.m_buffer)
            equal = memcmp(m_buffer->m_data, other.m_buffer->m_data, other.m_size) == 0;
    }
    return equal;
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

void CHBMemoryStream::append(CHBInputStream &stream, unsigned size)
{
    reserve(m_size + size, m_buffer->owners() > 1);
    if (m_buffer && size)
        m_size += stream.read(&m_buffer->m_data[m_size], size);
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
