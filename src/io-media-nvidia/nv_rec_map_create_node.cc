/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad -linkonce=_ZNSt8_Rb_treeIiSt4pairIKi5NvRecESt10_Select1stIS3_ESt4lessIiESaIS3_EE14_M_create_nodeERKS3_=FUN_08103e80 */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _Znaj=0x08044fdc atexit=0x08045b1c _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>

struct NvRec {
    NvRec(const NvRec &);
    char d[0x51c];
};
typedef std::pair<const int, NvRec> P;
typedef std::_Rb_tree<int, P, std::_Select1st<P>, std::less<int>, std::allocator<P> > T;
__asm__(".set _ZN5NvRecC1ERKS_, FUN_08103a80");

template T::_Link_type T::_M_create_node(const P &);
