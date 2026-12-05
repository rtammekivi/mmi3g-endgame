/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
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

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

class CNvDescriptor;

struct NvDescLStr {
    gx_ustr s;
    NvDescLStr() {}
};

struct NvDescShortEvent {
    NvDescShortEvent() { lang = 0; }
    union {
        unsigned lang;
        unsigned char lc[4];
    };
    NvDescLStr name;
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
    virtual int OnShortEvent(NvDescShortEvent *i);
};

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int ParseShortEvent(CNvDescriptor *d, NvDescShortEvent *i);
    int OnShortEvent(CNvDescriptor *d) __asm__("FUN_081b5c40");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::OnShortEvent(CNvDescriptor *const d)
{
    NvDescShortEvent info;
    int r = ParseShortEvent(d, &info);

    if (listener)
        listener->OnShortEvent(&info);
    return r;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSaItED1Ev, FUN_08063a36");
