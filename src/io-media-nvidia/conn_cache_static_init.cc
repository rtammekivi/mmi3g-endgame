/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ci_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ci_gthr_##x()
#include <vector>

struct ci_lock {
    char d[8];
};
void ci_lock_ctor(ci_lock *l) throw() __asm__("FUN_08165320");
void ci_lock_dtor(ci_lock *l) throw() __asm__("FUN_08165400");

struct ci_vec_words {
    void *start;
    void *finish;
    void *end;
};

struct ci_ent {
    void *p;
    unsigned short key;
    int v;
    ~ci_ent() {}
};

typedef std::vector<ci_ent> ci_vec;

static inline void ci_vec_init(ci_vec_words *w, const std::allocator<ci_ent> &)
{
    w->start = 0;
    w->finish = 0;
    w->end = 0;
}

extern ci_vec ci_list __asm__("d_08383448");
extern ci_lock ci_mutex __asm__("d_08383454");

void ci_static_init(int init, int prio) __asm__("FUN_08273d80");
void ci_static_init(int init, int prio)
{
    if (prio == 0xffff && init == 1)
        ci_vec_init((ci_vec_words *)&ci_list, std::allocator<ci_ent>());
    if (prio == 0xffff && init == 1)
        ci_lock_ctor(&ci_mutex);
    if (prio == 0xffff && init == 0)
        ci_lock_dtor(&ci_mutex);
    if (prio == 0xffff && init == 0)
        ci_list.~ci_vec();
}

struct ci_item {
    int a;
    int b;
    int open;
    int v;
};

void ci_item_init2(ci_item *e) __asm__("FUN_08273e40");
void ci_item_init2(ci_item *e)
{
    e->a = 0;
    e->b = 0;
    e->open = 1;
    e->v = 0;
}

void ci_item_init1(ci_item *e) __asm__("FUN_08273e60");
void ci_item_init1(ci_item *e)
{
    e->a = 0;
    e->b = 0;
    e->open = 1;
    e->v = 0;
}

int ci_item_close(ci_item *e) __asm__("FUN_08273e80");
int ci_item_close(ci_item *e)
{
    if (e->open == 0)
        return 0x8000000a;
    e->open = 0;
    return 0;
}

int ci_item_reopen(ci_item *e) __asm__("FUN_08273ea0");
int ci_item_reopen(ci_item *e)
{
    e->open = 1;
    return 0;
}

int ci_item_is_open(ci_item *e) __asm__("FUN_08273ec0");
int ci_item_is_open(ci_item *e)
{
    return e->open;
}

int ci_item_value(ci_item *e) __asm__("FUN_08273ee0");
int ci_item_value(ci_item *e)
{
    return e->v;
}

void ci_item_set_value(ci_item *e, int v) __asm__("FUN_08273f00");
void ci_item_set_value(ci_item *e, int v)
{
    e->v = v;
}
