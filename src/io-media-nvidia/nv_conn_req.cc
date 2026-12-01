/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZN30CNvNetDirectoryGenericResponseC1Ev=0x082766e0 _ZN30CNvNetDirectoryGenericResponseD1Ev=0x08276720 _ZN30CNvNetDirectoryGenericResponse11DeserializeEP9INvBuffer=0x082767e0 _ZN27CNvNetDirectoryBoolResponseC1Ev=0x08276920 _ZN27CNvNetDirectoryBoolResponse11DeserializeEP9INvBuffer=0x08276a00 _ZN27CNvNetDirectoryBasicCommand9SerializeEP9INvBuffer=0x08276560 */
#include "nv_conn_req.h"

extern char cr_req_a_vt[] __asm__("d_082c1914");
int cr_local_a(const char *n) __asm__("FUN_081747c0");
int cr_req_a(cr_link *l, const char *n) __asm__("FUN_082330c0");
int cr_req_a(cr_link *const l, const char *const n) CR_BODY(cr_req_a_vt, cr_local_a(n))

extern char cr_req_b_vt[] __asm__("d_082c18f8");
int cr_local_b(const char *n) __asm__("FUN_081751e0");
int cr_req_b(cr_link *l, const char *n) __asm__("FUN_08233ac0");
int cr_req_b(cr_link *const l, const char *const n) CR_BODY(cr_req_b_vt, cr_local_b(n))

extern char cr_req_c_vt[] __asm__("d_082c18c0");
int cr_local_c(const char *n) __asm__("FUN_08175900");
int cr_req_c(cr_link *l, const char *n) __asm__("FUN_082344c0");
int cr_req_c(cr_link *const l, const char *const n) CR_BODY(cr_req_c_vt, cr_local_c(n))

extern char cr_req_d_vt[] __asm__("d_082c18a4");
int cr_local_d(const char *n, int &a) __asm__("FUN_08175f80");
int cr_req_d(cr_link *l, const char *n, int &a) __asm__("FUN_08234ec0");
int cr_req_d(cr_link *const l, const char *const n, int &a) CR_BODY_OUT(cr_req_d_vt, cr_local_d(n, a))

CR_SETS
