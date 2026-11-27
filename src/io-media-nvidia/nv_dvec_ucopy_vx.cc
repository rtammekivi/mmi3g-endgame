/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c memmove=0x080450d8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

struct dvvx_e20 {
    unsigned a, b, c, d, e;
};

struct dvvx_e8 {
    unsigned a, b;
};

typedef std::vector<dvvx_e20> dvvx_v20;
typedef std::vector<dvvx_e8> dvvx_v8;

template<> dvvx_e20 *std::__uninitialized_copy_aux<dvvx_v20::const_iterator, dvvx_e20 *>(dvvx_v20::const_iterator, dvvx_v20::const_iterator, dvvx_e20 *, __false_type) __attribute__((nothrow));
template<> dvvx_e8 *std::__uninitialized_copy_aux<dvvx_v8::const_iterator, dvvx_e8 *>(dvvx_v8::const_iterator, dvvx_v8::const_iterator, dvvx_e8 *, __false_type) __attribute__((nothrow));

struct dvvx_item20 {
    unsigned a, b, c, d, e;
    dvvx_v20 v;
};

struct dvvx_item8 {
    unsigned a, b;
    dvvx_v8 v;
};

struct dvvx_itemu8 {
    unsigned a, b, c;
    std::vector<unsigned char> v;
};

typedef __gnu_cxx::__normal_iterator<dvvx_item20 *, std::vector<dvvx_item20> > dvvx_it20;
typedef __gnu_cxx::__normal_iterator<dvvx_item8 *, std::vector<dvvx_item8> > dvvx_it8;
typedef __gnu_cxx::__normal_iterator<dvvx_itemu8 *, std::vector<dvvx_itemu8> > dvvx_itu8;

template dvvx_it20 std::__uninitialized_copy_aux<dvvx_it20, dvvx_it20>(dvvx_it20, dvvx_it20, dvvx_it20, __false_type);
template dvvx_it8 std::__uninitialized_copy_aux<dvvx_it8, dvvx_it8>(dvvx_it8, dvvx_it8, dvvx_it8, __false_type);
template dvvx_itu8 std::__uninitialized_copy_aux<dvvx_itu8, dvvx_itu8>(dvvx_itu8, dvvx_itu8, dvvx_itu8, __false_type);

struct dvvx_iface {
    const void *vptr;
};

extern const char dvvx_vt_tp[] __asm__("d_082ba26c");
extern const char dvvx_vt_dp[] __asm__("d_082ba158");
extern const char dvvx_vt_sf[] __asm__("d_082ba144");

template <const char *VT> void dvvx_dtor(dvvx_iface *p)
{
    p->vptr = VT;
}

template <const char *VT> void dvvx_ddel(dvvx_iface *p)
{
    p->vptr = VT;
    operator delete(p);
}

template void dvvx_dtor<dvvx_vt_tp>(dvvx_iface *p);
template void dvvx_ddel<dvvx_vt_tp>(dvvx_iface *p);
template void dvvx_dtor<dvvx_vt_dp>(dvvx_iface *p);
template void dvvx_ddel<dvvx_vt_dp>(dvvx_iface *p);
template void dvvx_dtor<dvvx_vt_sf>(dvvx_iface *p);
template void dvvx_ddel<dvvx_vt_sf>(dvvx_iface *p);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvvx_e20St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c90c0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK7dvvx_e8St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c9840\n"
        ".global FUN_081cc1e0\n.set FUN_081cc1e0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP11dvvx_item20St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081cc440\n.set FUN_081cc440, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10dvvx_item8St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081cc660\n.set FUN_081cc660, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP11dvvx_itemu8St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
