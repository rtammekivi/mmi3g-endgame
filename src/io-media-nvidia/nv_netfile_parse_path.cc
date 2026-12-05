/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 strlen=0x08045d20 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs4_Rep11_S_terminalE=0x08380540 _ZSt20__throw_out_of_rangePKc=0x08045cf0 _ZNSsC1EPKcRKSaIcE=0x08045a74 _ZNSsC1ERKSsjj=0x08045b4c _ZNKSs4findEPKcjj=0x080452c4 _ZNSs6assignERKSs=0x080453e4 */
#include <pthread.h>
#pragma weak pthread_create
static inline int pr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) pr_gthr_##x()
#include <string>

extern const char s_dslash[] __asm__("s_082b840c");
extern const char s_slash[] __asm__("s_082b8410");
extern const char s_substr[] __asm__("s_082b8414");

static inline std::string pr_substr(const std::string &s, std::string::size_type pos, std::string::size_type n)
{
    if (pos > s.size())
        std::__throw_out_of_range(s_substr);
    return std::string(s, pos, n);
}

struct INvSocket {
    static int AddressStringToU32(unsigned *addr, const char *s);
};

struct INvNetFile {
    static int ParseRemotePath(const char *path, unsigned &addr, std::string &rest);
};

__asm__(".set _ZN9INvSocket18AddressStringToU32EPjPKc, FUN_0816e8c0\n"
        ".global FUN_08183080\n.set FUN_08183080, _ZN10INvNetFile15ParseRemotePathEPKcRjRSs");

int INvNetFile::ParseRemotePath(const char *path, unsigned &addr, std::string &rest)
{
    std::string s(path);
    addr = 0;
    rest = s;
    std::string::size_type a = s.find(s_dslash);
    if (a != std::string::npos) {
        std::string::size_type b = s.find(s_slash, a + 2);
        if (b != std::string::npos) {
            INvSocket::AddressStringToU32(&addr, pr_substr(s, a + 2, b - a - 2).c_str());
            if (addr != 0xffffffff && addr != 0) {
                rest = pr_substr(s, b + 1, s.size() - b - 1);
                return 1;
            }
        }
    }
    return 0;
}
