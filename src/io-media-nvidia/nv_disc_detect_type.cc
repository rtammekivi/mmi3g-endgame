/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_Z14nv_disc_detectRK6nv_uniPi=d_0837b004 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int dd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) dd_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];

struct nv_uni {
    ustr s;
    nv_uni &operator+=(const char *c) __asm__("FUN_080b7360");
    nv_uni &operator=(const nv_uni &o) __asm__("FUN_080ba480");
};

int fk_pair_ok(nv_uni &s, int &ok) __asm__("FUN_08175f80");
static inline bool nv_ok(int r) { return r >= 0; }

extern const char s_svcd_info[] __asm__("s_082a86d0");
extern const char s_info_svd[] __asm__("s_082a86e0");
extern const char s_vcd_info[] __asm__("s_082a86ec");
extern const char s_info_vcd[] __asm__("s_082a86fc");
extern const char s_audio_ts_ifo[] __asm__("s_082a8708");
extern const char s_audio_ts[] __asm__("s_082a8720");
extern const char s_video_ts_ifo[] __asm__("s_082a8730");
extern const char s_video_ts[] __asm__("s_082a8748");
extern const char s_pictures[] __asm__("s_082a8758");
extern const char s_info_cd[] __asm__("s_082a8764");
extern const char s_fujifilm[] __asm__("s_082a8770");

int nv_disc_detect(const nv_uni &path, int *type);
__asm__(".global FUN_080bc6c0\n.set FUN_080bc6c0, _Z14nv_disc_detectRK6nv_uniPi");

int nv_disc_detect(const nv_uni &path, int *type)
{
    nv_uni s;
    int ok = 0;

    s = path;
    s += s_svcd_info;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 4;
        return 0;
    }
    s = path;
    s += s_info_svd;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 4;
        return 0;
    }
    s = path;
    s += s_vcd_info;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 3;
        return 0;
    }
    s = path;
    s += s_info_vcd;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 3;
        return 0;
    }
    s = path;
    s += s_audio_ts_ifo;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 5;
        return 0;
    }
    s = path;
    s += s_audio_ts;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 5;
        return 0;
    }
    s = path;
    s += s_video_ts_ifo;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 6;
        return 0;
    }
    s = path;
    s += s_video_ts;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        *type = 6;
        return 0;
    }
    s = path;
    s += s_pictures;
    if (nv_ok(fk_pair_ok(s, ok)) && ok) {
        s = path;
        s += s_info_cd;
        if (nv_ok(fk_pair_ok(s, ok)) && ok) {
            *type = 2;
            return 0;
        }
        s = path;
        s += s_fujifilm;
        if (nv_ok(fk_pair_ok(s, ok)) && ok) {
            *type = 2;
            return 0;
        }
    }
    *type = 7;
    return 0;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
