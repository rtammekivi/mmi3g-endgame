/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 __cxa_begin_catch=0x08045bb8 __cxa_rethrow=0x0804500c __cxa_end_catch=0x08045480 memcpy=0x0804524c */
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

struct NvDescIaEvent {
    unsigned a;
    NvDescIaTriple b;
    NvDescIaTripleB c;
    unsigned d;
    void *e;
    unsigned f;
    std::vector<CNvDescriptor> descs;
};

typedef __gnu_cxx::__normal_iterator<NvDescIaEvent *, std::vector<NvDescIaEvent> > ft_ie_iter;

extern template std::vector<CNvDescriptor> &std::vector<CNvDescriptor>::operator=(const std::vector<CNvDescriptor> &);
extern template ft_ie_iter std::__uninitialized_copy_aux<ft_ie_iter, ft_ie_iter>(ft_ie_iter, ft_ie_iter, ft_ie_iter, __false_type);
extern template CNvDescriptor *std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<const CNvDescriptor *, std::vector<CNvDescriptor> >, CNvDescriptor *>(__gnu_cxx::__normal_iterator<const CNvDescriptor *, std::vector<CNvDescriptor> >, __gnu_cxx::__normal_iterator<const CNvDescriptor *, std::vector<CNvDescriptor> >, CNvDescriptor *, __false_type);

template ft_ie_iter std::vector<NvDescIaEvent>::erase(ft_ie_iter, ft_ie_iter);
template void std::vector<NvDescIaEvent>::_M_insert_aux(ft_ie_iter, const NvDescIaEvent &);

__asm__(".set _ZNSt6vectorI13CNvDescriptorSaIS0_EEaSERKS2_, FUN_081ccb20\n"
        ".global FUN_081c0f60\n"
        ".set FUN_081c0f60, _ZNSt6vectorI13NvDescIaEventSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP13NvDescIaEventSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cb0c0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK13CNvDescriptorSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".global FUN_081c56c0\n"
        ".set FUN_081c56c0, _ZNSt6vectorI13NvDescIaEventSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
