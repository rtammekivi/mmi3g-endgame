/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

class dvdd_desc {
public:
    dvdd_desc(const dvdd_desc &o);
    virtual ~dvdd_desc();

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

typedef std::vector<dvdd_desc> dvdd_vdesc;

template<> dvdd_desc *std::__uninitialized_copy_aux<dvdd_vdesc::const_iterator, dvdd_desc *>(dvdd_vdesc::const_iterator, dvdd_vdesc::const_iterator, dvdd_desc *, __false_type);

struct dvdd_item {
    unsigned a, b;
    dvdd_vdesc descs;
};

struct dvdd_item2 {
    unsigned a, b;
    dvdd_vdesc descs;
};

struct dvdd_item3 {
    unsigned a, b, c, d, e;
    dvdd_vdesc descs;
};

typedef __gnu_cxx::__normal_iterator<dvdd_item *, std::vector<dvdd_item> > dvdd_it;
typedef __gnu_cxx::__normal_iterator<dvdd_item2 *, std::vector<dvdd_item2> > dvdd_it2;
typedef __gnu_cxx::__normal_iterator<dvdd_item3 *, std::vector<dvdd_item3> > dvdd_it3;

template dvdd_it std::__uninitialized_copy_aux<dvdd_it, dvdd_it>(dvdd_it, dvdd_it, dvdd_it, __false_type);
template dvdd_it2 std::__uninitialized_copy_aux<dvdd_it2, dvdd_it2>(dvdd_it2, dvdd_it2, dvdd_it2, __false_type);
template dvdd_it3 std::__uninitialized_copy_aux<dvdd_it3, dvdd_it3>(dvdd_it3, dvdd_it3, dvdd_it3, __false_type);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK9dvdd_descSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".global FUN_081ca700\n.set FUN_081ca700, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvdd_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081caa40\n.set FUN_081caa40, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10dvdd_item2St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081cad80\n.set FUN_081cad80, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10dvdd_item3St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
