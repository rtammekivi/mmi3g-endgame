/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZN30CNvNetDirectoryGenericResponseC2Ev=0x082766c0 _ZN30CNvNetDirectoryGenericResponseD2Ev=0x08276700 _ZN30CNvNetDirectoryGenericResponse11DeserializeEP9INvBuffer=0x082767e0 _ZN27CNvNetDirectoryBoolResponseC1Ev=0x08276920 _ZN27CNvNetDirectoryBoolResponse11DeserializeEP9INvBuffer=0x08276a00 _ZN27CNvNetDirectoryBasicCommand9SerializeEP9INvBuffer=0x08276560 */
#include "nv_conn_req.h"

template <char *VT>
struct cr_gresp : CNvNetDirectoryGenericResponse {
    cr_gresp() { *(void **)this = VT; }
    ~cr_gresp() { *(void **)this = VT; }
};

#define CR_BODY_G(vt, rvt, local)              \
    {                                          \
        std::string s;                         \
        int id = 0;                            \
        cr_resolve(n, s, &id);                 \
        if (id == 0)                           \
            return local;                      \
        int r = cr_link_open(l, id);           \
        if (__builtin_expect(r < 0, 1))        \
            return r;                          \
        {                                      \
            cr_req<vt> q;                      \
            cr_gresp<rvt> v;                   \
            q.str = s;                         \
            q.put(l->buf);                     \
            r = cr_link_call(l, id);           \
            if (__builtin_expect(r < 0, 1))    \
                return r;                      \
            v.get(l->buf);                     \
            return v.b;                        \
        }                                      \
    }

extern char cr_req_g_vt[] __asm__("d_082c171c");
extern char cr_resp_g_vt[] __asm__("d_082c1700");
int cr_local_g(const char *n) __asm__("FUN_0822bd60");
int cr_req_g(cr_link *l, const char *n) __asm__("FUN_0823d040");
int cr_req_g(cr_link *const l, const char *const n) CR_BODY_G(cr_req_g_vt, cr_resp_g_vt, cr_local_g(n))

extern char cr_req_h_vt[] __asm__("d_082c16e4");
extern char cr_resp_h_vt[] __asm__("d_082c16c8");
int cr_local_h(const char *n) __asm__("FUN_0822c200");
int cr_req_h(cr_link *l, const char *n) __asm__("FUN_0823daa0");
int cr_req_h(cr_link *const l, const char *const n) CR_BODY_G(cr_req_h_vt, cr_resp_h_vt, cr_local_h(n))

CR_SETS
