/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -lsda=_Z12ExtractEntryP6direntRSsRN12INvDirectory16NvDirectoryEntryE=d_0837e808 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 realpath=0x080453fc _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 strlen=0x08045d20 stat=0x08045bf4 _ZNSs6assignEPKcj=0x08044fe8 _ZNKSs7compareEPKc=0x080451bc */
#include <pthread.h>
#pragma weak pthread_create
static inline int ge_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ge_gthr_##x()
#include <string>
#include <dirent.h>
#include <sys/stat.h>

typedef std::basic_string<unsigned short> ge_ustr;
template<> void ge_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ge_ustr::size_type ge_ustr::_S_empty_rep_storage[4];

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

struct CNvUnicode : ge_ustr {
    CNvUnicode() {}
    int ExtractUTF8(std::string &s) const;
    int AssignUTF8(const char *s);
    int AppendUTF8(const char *s);
    int AppendLatin1(const char *s);
};

struct INvDirectory {
    struct NvDirectoryEntry {
        unsigned attr;
        CNvUnicode name;
    };
};

__asm__(".set _ZNK10CNvUnicode11ExtractUTF8ERSs, FUN_080b8820\n"
        ".set _ZN10CNvUnicode10AssignUTF8EPKc, FUN_080b7640\n"
        ".set _ZN10CNvUnicode10AppendUTF8EPKc, FUN_080b7700\n"
        ".set _ZN10CNvUnicode12AppendLatin1EPKc, FUN_080b7360\n"
        ".global FUN_0822f220\n.set FUN_0822f220, _Z12ExtractEntryP6direntRSsRN12INvDirectory16NvDirectoryEntryE");

extern const char ge_dot[] __asm__("s_082bca14");
extern const char ge_dotdot[] __asm__("s_082bca18");
extern const char ge_lost[] __asm__("s_082bc97c");
extern const char ge_recycler[] __asm__("s_082bc988");
extern const char ge_slash[] __asm__("s_082bc994");

int ExtractEntry(dirent *d, std::string &path, INvDirectory::NvDirectoryEntry &e)
{
    int r = 0x8000000a;
    std::string name;
    name = d->d_name;
    if (name != ge_dot && name != ge_dotdot && name != ge_lost && name != ge_recycler && !name.empty()) {
        e.name.AssignUTF8(name.c_str());
        struct stat st;
        std::string utf8;
        CNvUnicode full;
        full.AssignUTF8(path.c_str());
        full.AppendLatin1(ge_slash);
        full.AppendUTF8(name.c_str());
        full.ExtractUTF8(utf8);
        stat(utf8.c_str(), &st);
        if (S_ISREG(st.st_mode))
            e.attr = 1;
        else if (S_ISDIR(st.st_mode))
            e.attr = 0;
        else
            e.attr = 2;
        r = 0;
    }
    return r;
}
