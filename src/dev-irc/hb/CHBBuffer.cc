/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN14HBSharedBufferC1Ej=0x0806c768 _ZN14HBSharedBufferD1Ev=0x0806c7b8 */
extern "C" void *memcpy(void *dst, const void *src, unsigned n);

struct HBSharedRep {
    unsigned m_references;
    unsigned m_size;
    char *m_data;
};

class HBSharedBuffer {
public:
    HBSharedBuffer(unsigned size);
    ~HBSharedBuffer();
    HBSharedBuffer &operator=(const HBSharedBuffer &other) __asm__("FUN_0806c7d8");
    char *data() const { return m_rep->m_data; }
    unsigned size() const { return m_rep->m_size; }
    unsigned references() const { return m_rep->m_references; }

private:
    HBSharedRep *m_rep;
};

class CHBBuffer {
public:
    void resize(unsigned size, int detach) __asm__("FUN_080686ec");
    void reserve(unsigned size, int detach) __asm__("FUN_08068758");
    int write(const void *data, unsigned size, unsigned offset) __asm__("FUN_08068788");

private:
    HBSharedBuffer m_buffer;
};

static inline unsigned smaller(unsigned a, unsigned b)
{
    if (a < b)
        return a;
    return b;
}

static inline unsigned larger(unsigned a, unsigned b)
{
    if (a > b)
        return a;
    return b;
}

void CHBBuffer::resize(unsigned size, int detach)
{
    if (size != m_buffer.size() || detach) {
        HBSharedBuffer copy(size);
        unsigned n = smaller(size, m_buffer.size());
        if (n)
            memcpy(copy.data(), m_buffer.data(), n);
        m_buffer = copy;
    }
}

void CHBBuffer::reserve(unsigned size, int detach)
{
    if (size > m_buffer.size() || detach)
        resize(larger(size, m_buffer.size()), detach);
}

int CHBBuffer::write(const void *data, unsigned size, unsigned offset)
{
    int done = 0;
    if (data) {
        reserve(size + offset, m_buffer.references() > 1);
        memcpy(m_buffer.data() + offset, data, size);
        done = size;
    }
    return done;
}
