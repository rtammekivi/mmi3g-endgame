/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV15CHBMemoryStream=0x093d58a0 _ZN11CHBIOStreamC2Ev=0x08095a50 _ZN11CHBIOStreamD2Ev=0x08095a84 _ZN15CHBMemoryStreamC1Ej=0x0807dc60 _ZN15CHBMemoryStreamC2Ej=0x0807dcb4 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamC2Ev=0x0807dd58 _ZN18CHBSharedBufferRefC1EP15CHBSharedBuffer=0x0807d398 */
#pragma interface

class CHBInputStream {
public:
    virtual int read(void *data, int size) = 0;
};

class CHBOutputStream {
public:
    virtual int write(const void *data, int size) = 0;
};

class CHBIOStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBIOStream();
    virtual ~CHBIOStream();
    virtual bool hasData() const = 0;
    virtual void vf16() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf32() = 0;
};

class CHBSharedBuffer {
public:
    static CHBSharedBuffer *create(unsigned size) __asm__("FUN_0807d9f4");
};

class CHBSharedBufferRef {
public:
    CHBSharedBufferRef(CHBSharedBuffer *buffer);
    ~CHBSharedBufferRef();

private:
    CHBSharedBuffer *m_buffer;
};

class CHBMemoryStream : public CHBIOStream {
public:
    CHBMemoryStream();
    CHBMemoryStream(unsigned capacity);
    virtual ~CHBMemoryStream();
    virtual bool hasData() const __asm__("FUN_0807d9b0");

private:
    CHBSharedBufferRef m_buffer;
    unsigned m_capacity;
    unsigned m_written;
    unsigned m_read;
};

CHBMemoryStream::CHBMemoryStream()
    : m_buffer(CHBSharedBuffer::create(0)), m_capacity(0), m_written(0), m_read(0)
{
}

CHBMemoryStream::CHBMemoryStream(unsigned capacity)
    : m_buffer(CHBSharedBuffer::create(capacity)), m_capacity(capacity), m_written(0), m_read(0)
{
}

bool CHBMemoryStream::hasData() const
{
    return m_read < m_written;
}
