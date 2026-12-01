/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZdlPv=0x08045420 */
#include <pthread.h>
#pragma weak pthread_create
static inline int tll_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) tll_gthr_##x()
#include <vector>
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];

struct nv_uni {
    ustr s;
    nv_uni &operator+=(const char *c) __asm__("FUN_080b7360");
};

typedef std::vector<std::string> VS;

struct tll_events {
    virtual ~tll_events() throw();
    virtual int v2();
    virtual int add_name(const char *name);
    virtual int v4();
    VS *v;
    int parse(const nv_uni &path, VS *out) __asm__("FUN_08272340");
};

extern const char s_mediashare[] __asm__("s_082c1264");
extern const char s_video[] __asm__("s_082c1270");
extern const char s_picture[] __asm__("s_082c1284");
extern const char s_music[] __asm__("s_082c1298");

int tll_media_dir(nv_uni *out, int vendor, int product) __asm__("FUN_08292200");

int tll_load_shares(int kind, VS *out) __asm__("FUN_08272760");
int tll_load_shares(int kind, VS *const out)
{
    nv_uni path;
    tll_media_dir(&path, 0, 0);
    path += s_mediashare;
    if (kind == 0)
        path += s_music;
    else if (kind == 1)
        path += s_picture;
    else
        path += s_video;
    tll_events ev;
    return ev.parse(path, out);
}

int tll_events_v2(void *e) __asm__("FUN_08272b60");
int tll_events_v2(void *e)
{
    return 0;
}

int tll_events_v4(void *e) __asm__("FUN_08272b80");
int tll_events_v4(void *e)
{
    return 0;
}

void tll_delete(void *p) __asm__("_ZdlPv");

void tll_events_d0(void **e) __asm__("FUN_08272ba0");
void tll_events_d0(void **e)
{
    *e = (void *)0x082c134c;
    tll_delete(e);
}

__asm__(".set _ZN10tll_eventsD1Ev, FUN_08272bc0\n"
        ".set _ZTV10tll_events, 0x082c1214 - 8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
