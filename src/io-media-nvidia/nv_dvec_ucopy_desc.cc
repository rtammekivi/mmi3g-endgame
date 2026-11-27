/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c */
#include <vector>

class dvud_desc {
public:
    dvud_desc(const dvud_desc &o);
    virtual ~dvud_desc();

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

typedef __gnu_cxx::__normal_iterator<dvud_desc *, std::vector<dvud_desc> > dvud_it;

template dvud_it std::__uninitialized_copy_aux<dvud_it, dvud_it>(dvud_it, dvud_it, dvud_it, __false_type);

__asm__(".set _ZN9dvud_descC1ERKS_, FUN_081139a0\n"
        ".global FUN_081ca560\n.set FUN_081ca560, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvud_descSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
