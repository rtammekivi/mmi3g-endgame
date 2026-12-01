/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int tpp_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) tpp_gthr_##x()
#include <vector>
#include <string>

typedef std::vector<std::string> VS;
template<> VS::iterator VS::erase(VS::iterator, VS::iterator);

struct tpp_mutex {
    int d[2];
    tpp_mutex();
    ~tpp_mutex();
};

struct tpp_parser {
    tpp_mutex m;
    void *events;
    tpp_parser() : events(0) {}
    int set_events(void *e) __asm__("FUN_082736c0");
    int parse(const char *file) __asm__("FUN_08273720");
};

struct tpp_path;
int tpp_get_path(const tpp_path &p, std::string &s) __asm__("FUN_080b8820");

struct tpp_events {
    void *vt;
    VS *v;
    int parse(const tpp_path &path, VS *v);
};

int tpp_events::parse(const tpp_path &path, VS *out)
{
    v = out;
    out->clear();
    tpp_parser p;
    if (p.set_events(this) < 0)
        return 0x8000000a;
    std::string s;
    tpp_get_path(path, s);
    if (p.parse(s.c_str()) < 0)
        return 0x8000000a;
    return 0;
}

__asm__(".global FUN_08272340\n.set FUN_08272340, _ZN10tpp_events5parseERK8tpp_pathPSt6vectorISsSaISsEE\n"
        ".set _ZN9tpp_mutexC1Ev, FUN_08165320\n"
        ".set _ZN9tpp_mutexD1Ev, FUN_08165400\n"
        ".set _ZNSt6vectorISsSaISsEE5eraseEN9__gnu_cxx17__normal_iteratorIPSsS1_EES5_, FUN_082734e0");
