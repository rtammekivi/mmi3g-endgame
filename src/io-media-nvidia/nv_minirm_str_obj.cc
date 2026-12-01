/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _Znwj=0x08045c60 */
#include <pthread.h>
#pragma weak pthread_create
static inline int mr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) mr_gthr_##x()
#include <string>

struct mr_str {
    int a;
    int b;
    std::string s;
    mr_str() : a(0), b(0) {}
};

void mr_str_new(mr_str **out) __asm__("FUN_08228d60");
void mr_str_new2(mr_str **out) __asm__("FUN_08228f00");
void mr_str_delete(mr_str **p) __asm__("FUN_082290a0");
void mr_str_delete2(mr_str **p) __asm__("FUN_08229200");

void mr_str_new(mr_str **out)
{
    *out = new mr_str;
}

void mr_str_new2(mr_str **out)
{
    *out = new mr_str;
}

void mr_str_delete(mr_str **p)
{
    delete *p;
}

void mr_str_delete2(mr_str **p)
{
    delete *p;
}
