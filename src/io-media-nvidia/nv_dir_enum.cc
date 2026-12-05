/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 strlen=0x08045d20 stat=0x08045bf4 _ZNSs6assignEPKcj=0x08044fe8 _ZNKSs7compareEPKc=0x080451bc _ZNSs12_M_leak_hardEv=0x08045af8 opendir=0x080459e4 readdir=0x080453c0 closedir=0x08045d8c */
#include <pthread.h>
#pragma weak pthread_create
static inline int de_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) de_gthr_##x()
#include <string>
#include <vector>
#include <dirent.h>
#include <sys/stat.h>

typedef std::basic_string<unsigned short> de_ustr;
template<> void de_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> de_ustr::size_type de_ustr::_S_empty_rep_storage[4];

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

struct CNvUnicode : de_ustr {
    CNvUnicode() {}
    CNvUnicode(const CNvUnicode &o, unsigned n = (unsigned)-1);
    CNvUnicode &operator=(const CNvUnicode &o);
    int ExtractUTF8(std::string &s) const;
    int AssignUTF8(const char *s);
    int AppendUTF8(const char *s);
    int AppendLatin1(const char *s);
};

struct NvEnumResult {
    CNvUnicode name;
    unsigned isDir;
};

struct NvEnumRequest {
    int recursive;
    int dirs;
    int files;
    int hidden;
    int fullPath;
    int sort;
    int fileCount;
    int *cancel;
};

struct CNvSpecialFolders {
    static int ConvertPath(CNvUnicode &path, bool b);
};

struct CNvDirectory {
    static int EnumDirectory(const CNvUnicode &path, NvEnumRequest &req, std::vector<NvEnumResult> &out);
    static int MatchExtension(const NvEnumRequest &req, const CNvUnicode &name);
    static int SortDirectory(std::vector<NvEnumResult> &out);
};

template<> void std::vector<NvEnumResult>::_M_insert_aux(std::vector<NvEnumResult>::iterator, const NvEnumResult &);

__asm__(".set _ZN10CNvUnicodeC1ERKS_j, FUN_080b7040\n"
        ".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZNK10CNvUnicode11ExtractUTF8ERSs, FUN_080b8820\n"
        ".set _ZN10CNvUnicode10AssignUTF8EPKc, FUN_080b7640\n"
        ".set _ZN10CNvUnicode10AppendUTF8EPKc, FUN_080b7700\n"
        ".set _ZN10CNvUnicode12AppendLatin1EPKc, FUN_080b7360\n"
        ".set _ZN17CNvSpecialFolders11ConvertPathER10CNvUnicodeb, FUN_08271b80\n"
        ".set _ZN12CNvDirectory14MatchExtensionERK13NvEnumRequestRK10CNvUnicode, FUN_08173f60\n"
        ".set _ZN12CNvDirectory13SortDirectoryERSt6vectorI12NvEnumResultSaIS1_EE, FUN_08173f00\n"
        ".set _ZNSt6vectorI12NvEnumResultSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_0822fba0\n"
        ".global FUN_08229360\n.set FUN_08229360, _ZN12CNvDirectory13EnumDirectoryERK10CNvUnicodeR13NvEnumRequestRSt6vectorI12NvEnumResultSaIS6_EE");

extern const char de_lost[] __asm__("s_082bc97c");
extern const char de_recycler[] __asm__("s_082bc988");
extern const char de_slash[] __asm__("s_082bc994");

static inline int NV_SUCCEEDED(int r) { return r >= 0; }

int CNvDirectory::EnumDirectory(const CNvUnicode &path, NvEnumRequest &req, std::vector<NvEnumResult> &out)
{
    DIR *d;
    std::string dir;
    std::string name;
    CNvUnicode full;
    NvEnumResult res;
    if (path.ExtractUTF8(dir) < 0)
        return 0x8000000a;
    if (req.cancel && __builtin_expect(*req.cancel != 0, 0))
        return 0x8000000a;
    d = opendir(dir.c_str());
    if (!d)
        return 0;
    for (struct dirent *e = readdir(d); e; e = readdir(d)) {
        name = e->d_name;
        if (name[0] == '.')
            continue;
        if (name != de_lost && name != de_recycler && !name.empty()) {
            full.AssignUTF8(dir.c_str());
            full.AppendLatin1(de_slash);
            full.AppendUTF8(name.c_str());
            CNvSpecialFolders::ConvertPath(full, false);
            if (req.fullPath)
                res.name = full;
            else
                res.name.AssignUTF8(name.c_str());
            struct stat st;
            std::string utf8;
            full.ExtractUTF8(utf8);
            stat(utf8.c_str(), &st);
            if (__builtin_expect(S_ISDIR(st.st_mode), 1)) {
                res.isDir = 1;
                if (req.dirs)
                    out.push_back(res);
                if (req.recursive)
                    EnumDirectory(full, req, out);
            } else {
                res.isDir = 0;
                CNvUnicode u;
                u.AssignUTF8(name.c_str());
                if (NV_SUCCEEDED(MatchExtension(req, u))) {
                    if (req.files)
                        out.push_back(res);
                    req.fileCount++;
                }
            }
        }
    }
    closedir(d);
    if (req.sort)
        SortDirectory(out);
    return 0;
}
