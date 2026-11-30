/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 memcpy=0x0804524c */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>
#include <vector>
#include <string.h>

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescLStr {
    gx_ustr s;
    NvDescLStr() {}
    NvDescLStr(const NvDescLStr &o, int n = -1);
};

struct NvDescLangText {
    union {
        unsigned lang;
        unsigned char lc[4];
    };
    NvDescLStr text;
};

extern template class std::vector<NvDescLangText>;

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
    virtual void l33();
    virtual void l34();
    virtual void l35();
    virtual void l36();
    virtual void l37();
    virtual void l38();
    virtual void l39();
    virtual void l40();
    virtual void l41();
    virtual void l42();
    virtual void l43();
    virtual void l44();
    virtual void l45();
    virtual void l46();
    virtual int OnMlComponent(std::vector<NvDescLangText> *i);
};

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual int ParseMlComponent(CNvDescriptor *d, std::vector<NvDescLangText> *i);
    int ConvertString(gx_ustr *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
    int OnMlComponent(CNvDescriptor *d) __asm__("FUN_081bbbe0");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseMlComponent(CNvDescriptor *const d, std::vector<NvDescLangText> *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 5)
        return (int)0x8000000a;
    for (unsigned k = 2; k < len;) {
        NvDescLangText it;
        it.lang = 0;
        memcpy(it.lc, p + k, 3);
        unsigned n = p[k + 3];
        ConvertString(&it.text.s, n, p + k + 4);
        i->push_back(it);
        k += n + 4;
    }
    return 0;
}

int CNvDescriptorParser::OnMlComponent(CNvDescriptor *const d)
{
    std::vector<NvDescLangText> info;
    int r = ParseMlComponent(d, &info);

    if (listener)
        listener->OnMlComponent(&info);
    return r;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZN10NvDescLStrC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSt6vectorI14NvDescLangTextSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c7960\n"
        ".global FUN_081bb7e0\n"
        ".set FUN_081bb7e0, _ZN19CNvDescriptorParser16ParseMlComponentEP13CNvDescriptorPSt6vectorI14NvDescLangTextSaIS3_EE");
