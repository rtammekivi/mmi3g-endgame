/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int cp_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) cp_gthr_##x()
#include <string>
#include <vector>

typedef std::basic_string<unsigned short> cp_ustr;
template<> void cp_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> cp_ustr::size_type cp_ustr::_S_empty_rep_storage[4];

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

struct CNvUnicode : cp_ustr {
    CNvUnicode() {}
};

struct NvEnumResult {
    CNvUnicode name;
    unsigned isDir;
};

struct NvEnumRequest {
    int r0;
    int dirs;
    int files;
    int hidden;
    int fullPath;
    int r20;
    int fileCount;
    int *cancel;
    std::vector<std::string> exts;
    NvEnumRequest() : hidden(0), r20(0), fileCount(0), cancel(0) {}
};

static inline bool dt_failed(int r) { return r < 0; }

struct CNvDirectory {
    static int EnumDirectory(const CNvUnicode &path, NvEnumRequest &req, std::vector<NvEnumResult> &out);
    static int DeletePath(const CNvUnicode &path);
    static int CleanPath(const CNvUnicode &path);
    static int DeleteTree(const CNvUnicode &path);
};

__asm__(".set _ZN12CNvDirectory13EnumDirectoryERK10CNvUnicodeR13NvEnumRequestRSt6vectorI12NvEnumResultSaIS6_EE, FUN_08229360\n"
        ".set _ZN12CNvDirectory10DeletePathERK10CNvUnicode, FUN_0822c200\n"
        ".global FUN_081751e0\n.set FUN_081751e0, _ZN12CNvDirectory10DeleteTreeERK10CNvUnicode");

int CNvDirectory::DeleteTree(const CNvUnicode &path)
{
    std::vector<NvEnumResult> list;
    NvEnumRequest req;
    int r = 0;
    req.dirs = 1;
    req.fullPath = 1;
    req.files = 0;
    req.r0 = 1;
    r = EnumDirectory(path, req, list);
    bool ok = r >= 0;
    if (ok && !list.empty()) {
        for (std::vector<NvEnumResult>::iterator it = list.end() - 1; it >= list.begin(); --it) {
            if (dt_failed(CleanPath(it->name)))
                r = 0x8000000a;
            if (dt_failed(DeletePath(it->name)))
                r = 0x8000000a;
        }
    }
    if (dt_failed(CleanPath(path)))
        r = 0x8000000a;
    if (dt_failed(DeletePath(path)))
        r = 0x8000000a;
    return r;
}
