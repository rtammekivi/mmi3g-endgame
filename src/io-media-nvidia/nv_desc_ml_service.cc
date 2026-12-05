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
#include <string.h>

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

struct NvDescLangNames {
    union {
        unsigned lang;
        unsigned char lc[4];
    };
    NvDescLStr provider;
    NvDescLStr service;
};

extern template class std::vector<NvDescLangNames>;

struct CNvDescriptorParser {
    virtual int ParseMlServiceName(CNvDescriptor *d, std::vector<NvDescLangNames> *i);
    int ConvertString(gx_ustr *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
};

int CNvDescriptorParser::ParseMlServiceName(CNvDescriptor *const d, std::vector<NvDescLangNames> *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 5)
        return (int)0x8000000a;
    for (unsigned k = 2; k < len;) {
        NvDescLangNames it;
        it.lang = 0;
        unsigned char *q = p + k;
        memcpy(it.lc, q, 3);
        unsigned n = q[3];
        ConvertString(&it.provider.s, n, q + 4);
        unsigned m = p[k + n + 4];
        ConvertString(&it.service.s, m, q + n + 5);
        i->push_back(it);
        k = k + n + m + 5;
    }
    return 0;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSaItED1Ev, FUN_08063a36\n"
        ".set _ZN10NvDescLStrC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSt6vectorI15NvDescLangNamesSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c8000\n"
        ".global FUN_081ba780\n"
        ".set FUN_081ba780, _ZN19CNvDescriptorParser18ParseMlServiceNameEP13CNvDescriptorPSt6vectorI15NvDescLangNamesSaIS3_EE");
