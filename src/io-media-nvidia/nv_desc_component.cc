/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 memcpy=0x0804524c */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>
#include <string.h>

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

typedef gx_ustr NvDescString;

struct NvDescComponent {
    int stream_content;
    int component_type;
    int component_tag;
    union {
        char lang[4];
        int lc;
    };
    NvDescString text;
};

struct CNvDescriptorListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual void l14();
    virtual void l15();
    virtual void l16();
    virtual void l17();
    virtual void l18();
    virtual void l19();
    virtual void l20();
    virtual void l21();
    virtual void l22();
    virtual void l23();
    virtual void l24();
    virtual void l25();
    virtual void l26();
    virtual void l27();
    virtual void l28();
    virtual void l29();
    virtual void l30();
    virtual void l31();
    virtual void l32();
    virtual int OnComponent(NvDescComponent *i);
};

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int ParseComponent(CNvDescriptor *d, NvDescComponent *i);
    int ConvertString(NvDescString *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
    int OnComponent(CNvDescriptor *d) __asm__("FUN_081b80a0");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseComponent(CNvDescriptor *d, NvDescComponent *const i)
{
    unsigned char *p = d->getData();

    d->getLength();
    i->stream_content = p[2] & 0xf;
    i->component_type = p[3];
    i->component_tag = p[4];
    memcpy(i->lang, p + 5, 3);
    unsigned n = p[1] - 6;
    if (n)
        ConvertString(&i->text, n, p + 8);
    return 0;
}

int CNvDescriptorParser::OnComponent(CNvDescriptor *const d)
{
    NvDescComponent info;
    info.lc = 0;
    info.stream_content = 0;
    info.component_type = 0;
    info.component_tag = 0;
    int r = ParseComponent(d, &info);

    if (listener)
        listener->OnComponent(&info);
    return r;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
__asm__(".global FUN_081b7fe0\n.set FUN_081b7fe0, _ZN19CNvDescriptorParser14ParseComponentEP13CNvDescriptorP15NvDescComponent");
