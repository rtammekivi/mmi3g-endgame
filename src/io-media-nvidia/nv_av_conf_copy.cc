/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -fpcc-struct-return --param max-inline-insns-single=250 -nopad -linkonce=_ZN8NvAvConfC1ERKS_=FUN_08103a80 */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 memcpy=0x0804524c __movstr_i4_even=0x0804506c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <list>

struct NvVReq {
    int x[0x468 / 4];
};

struct CMediaAudioConf {
    short x[47];
};

struct NvByteArray {
    unsigned char *p;
    ~NvByteArray()
    {
        if (p)
            delete[] p;
        p = 0;
    }
};

struct NvGuid {
    unsigned char b[16];
};

struct NvAvItem {
    int d[5];
};

struct NvAvConf {
    int x0;
    int x4;
    NvGuid x8;
    NvVReq video;
    CMediaAudioConf audio;
    NvByteArray data;
    int size;
    int used;
    int pos;
    std::list<NvAvItem> list;
    int y[4];
    int z[4];
    int w[2];
};

__asm__(".set _ZNSt10_List_baseI8NvAvItemSaIS0_EE7__clearEv, FUN_081037a0\n"
        ".set _ZNSt4listI8NvAvItemSaIS0_EE6insertESt14_List_iteratorIS0_RS0_PS0_ERKS0_, FUN_08103900");
extern template void std::_List_base<NvAvItem, std::allocator<NvAvItem> >::__clear();
extern template std::list<NvAvItem>::iterator std::list<NvAvItem>::insert(std::list<NvAvItem>::iterator, const NvAvItem &);

inline void *operator new(unsigned, NvAvConf *p)
{
    return p;
}

template <int> void nv_av_conf_copy(NvAvConf *p, const NvAvConf &o)
{
    new (p) NvAvConf(o);
}
template void nv_av_conf_copy<0>(NvAvConf *, const NvAvConf &);
