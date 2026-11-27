/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

class dvad_desc {
public:
    virtual ~dvad_desc();

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

typedef std::vector<dvad_desc> dvad_vdesc;

template<> dvad_desc *std::__uninitialized_copy_aux<dvad_vdesc::const_iterator, dvad_desc *>(dvad_vdesc::const_iterator, dvad_vdesc::const_iterator, dvad_desc *, __false_type);

template dvad_desc *dvad_vdesc::_M_allocate_and_copy<dvad_vdesc::const_iterator>(size_type, dvad_vdesc::const_iterator, dvad_vdesc::const_iterator);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK9dvad_descSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".global FUN_081cd160\n.set FUN_081cd160, _ZNSt6vectorI9dvad_descSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_");
