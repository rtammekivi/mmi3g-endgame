/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

class CNvDescriptor {
public:
    CNvDescriptor &operator=(const CNvDescriptor &o);
    CNvDescriptor(const CNvDescriptor &o);
    virtual ~CNvDescriptor();

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

struct NvDescIaTriple {
    unsigned x;
    unsigned y;
    unsigned z;
};

struct NvDescIaTripleB {
    unsigned x;
    unsigned y;
    unsigned z;
};

struct NvDescIaDur {
    unsigned x;
};

struct NvDescIaEvent {
    unsigned a;
    NvDescIaTriple b;
    NvDescIaTripleB c;
    NvDescIaDur d;
    void *e;
    unsigned f;
    std::vector<CNvDescriptor> descs;
};

typedef __gnu_cxx::__normal_iterator<NvDescIaEvent *, std::vector<NvDescIaEvent> > ft_ie_iter;

extern template std::vector<CNvDescriptor> &std::vector<CNvDescriptor>::operator=(const std::vector<CNvDescriptor> &);

template ft_ie_iter std::vector<NvDescIaEvent>::erase(ft_ie_iter, ft_ie_iter);

__asm__(".set _ZNSt6vectorI13CNvDescriptorSaIS0_EEaSERKS2_, FUN_081ccb20\n"
        ".global FUN_081c0f60\n"
        ".set FUN_081c0f60, _ZNSt6vectorI13NvDescIaEventSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_");
