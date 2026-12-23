/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN16CHBByteStreamRefC1ERKS_=0x08069984 _ZN16CHBByteStreamRefD1Ev=0x08069960 */
extern "C" void *memcpy(void *dst, const void *src, unsigned n);
extern "C" void *memset(void *dst, int c, unsigned n);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");

struct CHBByteStreamData {
    int m_0;
    int m_4;
    char m_bytes[1];
};

class CHBByteStreamRef {
public:
    CHBByteStreamRef(const CHBByteStreamRef &other);
    ~CHBByteStreamRef();
    CHBByteStreamRef &operator=(void *data) __asm__("FUN_08069b7c");

    CHBByteStreamData *get() const { return m_p; }

    CHBByteStreamData *m_p;
};

void *hbByteStreamAlloc(unsigned size) __asm__("FUN_08069c3c");
unsigned hbByteStreamReferences(CHBByteStreamData *data) __asm__("FUN_080698e0");

class CHBByteStream {
public:
    virtual ~CHBByteStream();
    int read(void *data, unsigned size) __asm__("FUN_08069ae4");
    void reserve(unsigned capacity, int detach) __asm__("FUN_08069c74");
    int write(const void *data, unsigned size) __asm__("FUN_08069d48");

    unsigned capacity() const { return m_capacity; }

private:
    int m_4;
    CHBByteStreamRef m_data;
    unsigned m_capacity;
    unsigned m_size;
    unsigned m_position;
};

int CHBByteStream::read(void *data, unsigned size)
{
    int done = 0;
    if (size) {
        if (!data)
            hbAssertFailed(123, "CHBByteStream.cpp");
        else if (m_data.get()) {
            if (m_position + size <= m_size) {
                done = size;
                memcpy(data, m_data.m_p->m_bytes + m_position, size);
            } else {
                if (m_size > m_position) {
                    done = m_size - m_position;
                    memcpy(data, m_data.m_p->m_bytes + m_position, done);
                }
                memset((char *)data + done, 0, size - done);
            }
            m_position += done;
        }
    }
    return done;
}

void CHBByteStream::reserve(unsigned capacity, int detach)
{
    if (this->capacity() < capacity || detach) {
        CHBByteStreamRef old(m_data);
        m_data = hbByteStreamAlloc(capacity);
        if (!m_data.m_p)
            hbAssertFailed(181, "CHBByteStream.cpp");
        else {
            if (m_capacity < capacity) {
                memset(m_data.m_p->m_bytes + m_capacity, 0, capacity - m_capacity);
                if (old.get() && m_capacity)
                    memcpy(m_data.m_p->m_bytes, old.m_p->m_bytes, m_capacity);
            } else if (old.get() && capacity)
                memcpy(m_data.m_p->m_bytes, old.m_p->m_bytes, capacity);
            m_capacity = capacity;
        }
    }
}

int CHBByteStream::write(const void *data, unsigned size)
{
    int done = 0;
    if (size) {
        if (!data)
            hbAssertFailed(103, "CHBByteStream.cpp");
        else {
            unsigned references = hbByteStreamReferences(m_data.m_p);
            reserve(m_size + size, references > 1);
            if (!m_data.m_p)
                hbAssertFailed(106, "CHBByteStream.cpp");
            else {
                memcpy(m_data.m_p->m_bytes + m_size, data, size);
                m_size += size;
                done = size;
            }
        }
    }
    return done;
}
