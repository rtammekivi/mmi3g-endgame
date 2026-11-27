/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c _ZdlPv=0x08045420 */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

class CNvDescriptor {
public:
    CNvDescriptor &operator=(const CNvDescriptor &o);
    CNvDescriptor(const CNvDescriptor &o);
    CNvDescriptor(unsigned len, const void *src);
    CNvDescriptor();
    virtual void key();
    virtual ~CNvDescriptor();
    unsigned getLength() const;
    unsigned char *getData();
    void set(unsigned len, const void *src);

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

CNvDescriptor &CNvDescriptor::operator=(const CNvDescriptor &o)
{
    m_len = o.getLength();
    if (m_len)
        memcpy(m_data, const_cast<CNvDescriptor &>(o).getData(), m_len);
    return *this;
}

CNvDescriptor::CNvDescriptor(const CNvDescriptor &o)
{
    m_len = 0;
    m_len = o.getLength();
    if (m_len)
        memcpy(m_data, const_cast<CNvDescriptor &>(o).getData(), m_len);
}

CNvDescriptor::CNvDescriptor(unsigned len, const void *src)
{
    m_len = len;
    if (src)
        memcpy(m_data, src, len);
}

CNvDescriptor::CNvDescriptor()
{
    m_len = 0;
}

CNvDescriptor::~CNvDescriptor()
{
}

unsigned CNvDescriptor::getLength() const
{
    return m_len;
}

unsigned char *CNvDescriptor::getData()
{
    return m_data;
}

void CNvDescriptor::set(unsigned len, const void *src)
{
    m_len = len;
    if (src)
        memcpy(m_data, src, len);
}

extern "C" void FUN_081138a0(void) __attribute__((alias("_ZN13CNvDescriptoraSERKS_")));
extern "C" void FUN_08113920(void) __attribute__((alias("_ZN13CNvDescriptorC2ERKS_")));
extern "C" void FUN_081139a0(void) __attribute__((alias("_ZN13CNvDescriptorC1ERKS_")));
extern "C" void FUN_08113ac0(void) __attribute__((alias("_ZN13CNvDescriptorC1Ev")));
extern "C" void FUN_08113b00(void) __attribute__((alias("_ZN13CNvDescriptorD1Ev")));
extern "C" void FUN_08113b40(void) __attribute__((alias("_ZNK13CNvDescriptor9getLengthEv")));
extern "C" void FUN_08113b60(void) __attribute__((alias("_ZN13CNvDescriptor7getDataEv")));
extern "C" void FUN_08113b80(void) __attribute__((alias("_ZN13CNvDescriptor3setEjPKv")));
__asm__(".set _ZTV13CNvDescriptor, d_082b1dc8");
