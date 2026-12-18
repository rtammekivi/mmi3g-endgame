/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14HBSharedBuffer7releaseEv=0x0806c6fc _ZN14HBSharedBufferC1Ej=0x0806c768 _ZN14HBSharedBufferaSERKS_=0x0806c7d8 _ZN14HBSharedBuffer6addRefEv=0x0806c6d0 */
extern "C" {
int atomic_sub_value(volatile unsigned int *p, unsigned int v);
}

void *hbAlloc(unsigned int n) __asm__("FUN_0806a2ac");
void hbFreeSized(void *p, unsigned int n) __asm__("FUN_0806a378");

struct HBSharedRep {
    volatile unsigned int ref;
    unsigned int size;
    char *data;
};

extern HBSharedRep hbSharedNull __asm__("d_0807530c");

class HBSharedBuffer {
public:
    HBSharedBuffer(unsigned int size);
    HBSharedBuffer &operator=(const HBSharedBuffer &b);
    void addRef();
    void release();

private:
    HBSharedRep *m_rep;
};

void HBSharedBuffer::release()
{
    if (m_rep != &hbSharedNull) {
        bool alive = atomic_sub_value(&m_rep->ref, 1) != 1;
        if (!alive)
            hbFreeSized(m_rep, ((m_rep->size + 7) >> 3 << 3) + sizeof(HBSharedRep));
    }
    m_rep = &hbSharedNull;
}

HBSharedBuffer::HBSharedBuffer(unsigned int size)
{
    m_rep = &hbSharedNull;
    if (size) {
        HBSharedRep *rep = (HBSharedRep *)hbAlloc(((size + 7) >> 3 << 3) + sizeof(HBSharedRep));
        if (rep) {
            rep->ref = 1;
            rep->size = size;
            rep->data = (char *)(rep + 1);
            m_rep = rep;
        }
    }
}

HBSharedBuffer &HBSharedBuffer::operator=(const HBSharedBuffer &b)
{
    if (m_rep != b.m_rep) {
        release();
        m_rep = b.m_rep;
        addRef();
    }
    return *this;
}
