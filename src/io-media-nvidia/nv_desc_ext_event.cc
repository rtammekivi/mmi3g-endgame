/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <bits/c++config.h>
#include <bits/gthr.h>
#define __gthread_mutex_lock gx_mutex_lock
#define __gthread_mutex_unlock gx_mutex_unlock
inline int gx_mutex_lock(__gthread_mutex_t *mutex) __asm__("FUN_081c01a0");
inline int gx_mutex_lock(__gthread_mutex_t *mutex)
{
  if (__gthread_active_p ())
    return pthread_mutex_lock (mutex);
  else
    return 0;
}
inline int gx_mutex_unlock(__gthread_mutex_t *mutex) __asm__("FUN_081c01e0");
inline int gx_mutex_unlock(__gthread_mutex_t *mutex)
{
  if (__gthread_active_p ())
    return pthread_mutex_unlock (mutex);
  else
    return 0;
}
#include <string>
#include <vector>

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

struct NvDescExtItem {
    NvDescLStr desc;
    NvDescLStr item;
};

extern template class std::vector<NvDescExtItem>;

struct NvDescExtEvent {
    NvDescExtEvent() { number = 0; last = 0; lang = 0; }
    unsigned number;
    unsigned last;
    union {
        unsigned lang;
        unsigned char lc[4];
    };
    std::vector<NvDescExtItem> items;
    NvDescLStr text;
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
    virtual int OnExtendedEvent(NvDescExtEvent *i);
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
    virtual int ParseExtendedEvent(CNvDescriptor *d, NvDescExtEvent *i);
    int ConvertString(gx_ustr *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
    int OnExtendedEvent(CNvDescriptor *d) __asm__("FUN_081b6de0");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseExtendedEvent(CNvDescriptor *const d, NvDescExtEvent *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 6)
        return (int)0x8000000a;
    i->number = p[2] >> 4;
    i->last = p[2] & 15;
    i->lc[0] = p[3];
    i->lc[1] = p[4];
    i->lc[2] = p[5];
    unsigned n = p[6];
    unsigned k = 7;
    if (len < n + 7)
        return (int)0x8000000a;
    while (k < n + 7) {
        NvDescExtItem it;
        unsigned a = p[k++];
        ConvertString(&it.desc.s, a, p + k);
        k += a;
        unsigned b = p[k++];
        ConvertString(&it.item.s, b, p + k);
        k += b;
        i->items.push_back(it);
    }
    unsigned t = p[k++];
    if (len < n + t + 7)
        return (int)0x8000000a;
    ConvertString(&i->text.s, t, p + k);
    return 0;
}

int CNvDescriptorParser::OnExtendedEvent(CNvDescriptor *const d)
{
    NvDescExtEvent info;
    int r = ParseExtendedEvent(d, &info);

    if (listener)
        listener->OnExtendedEvent(&info);
    return r;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSaItED1Ev, FUN_08063a36\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_disposeERKS1_, FUN_08062fa0\n"
        ".set _ZN10NvDescLStrC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSt6vectorI13NvDescExtItemSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c67e0\n"
        ".global FUN_081b63c0\n"
        ".set FUN_081b63c0, _ZN19CNvDescriptorParser18ParseExtendedEventEP13CNvDescriptorP14NvDescExtEvent");
