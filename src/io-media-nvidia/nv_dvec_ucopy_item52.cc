/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

class dvpk_desc {
public:
    dvpk_desc(const dvpk_desc &o);
    virtual ~dvpk_desc();

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

typedef std::vector<dvpk_desc> dvpk_vdesc;

template<> dvpk_desc *std::__uninitialized_copy_aux<dvpk_vdesc::const_iterator, dvpk_desc *>(dvpk_vdesc::const_iterator, dvpk_vdesc::const_iterator, dvpk_desc *, __false_type);

struct dvpk_date {
    unsigned x, y, z;
};

struct dvpk_time {
    unsigned x, y, z;
};

struct dvpk_dur {
    unsigned x;
};

struct dvpk_item4 {
    unsigned a;
    dvpk_date s;
    dvpk_time t;
    dvpk_dur d;
    unsigned i, j;
    dvpk_vdesc descs;
};

typedef __gnu_cxx::__normal_iterator<dvpk_item4 *, std::vector<dvpk_item4> > dvpk_it4;

template dvpk_it4 std::__uninitialized_copy_aux<dvpk_it4, dvpk_it4>(dvpk_it4, dvpk_it4, dvpk_it4, __false_type);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK9dvpk_descSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".global FUN_081cb0c0\n.set FUN_081cb0c0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10dvpk_item4St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
