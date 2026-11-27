/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

extern template class std::vector<unsigned char>;

class CNvDescriptor {
public:
    virtual ~CNvDescriptor();
    CNvDescriptor &operator=(const CNvDescriptor &o);

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

struct NvDescErData {
    unsigned a;
    unsigned b;
    unsigned c;
    std::vector<unsigned char> data;
};

struct NvDescErItem {
    unsigned a;
    unsigned b;
    unsigned c;
};

template std::vector<NvDescErData>::iterator
std::vector<NvDescErData>::erase(std::vector<NvDescErData>::iterator, std::vector<NvDescErData>::iterator);
template std::vector<CNvDescriptor>::iterator
std::vector<CNvDescriptor>::erase(std::vector<CNvDescriptor>::iterator, std::vector<CNvDescriptor>::iterator);
template std::vector<NvDescErItem>::iterator
std::vector<NvDescErItem>::erase(std::vector<NvDescErItem>::iterator, std::vector<NvDescErItem>::iterator);

__asm__(".set _ZNSt6vectorIhSaIhEEaSERKS1_, FUN_081cca40\n"
        ".set _ZN13CNvDescriptoraSERKS_, FUN_081138a0\n"
        ".global FUN_081c0400\n"
        ".set FUN_081c0400, _ZNSt6vectorI12NvDescErDataSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_\n"
        ".global FUN_081c04e0\n"
        ".set FUN_081c04e0, _ZNSt6vectorI13CNvDescriptorSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_\n"
        ".global FUN_081c05a0\n"
        ".set FUN_081c05a0, _ZNSt6vectorI12NvDescErItemSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_");
