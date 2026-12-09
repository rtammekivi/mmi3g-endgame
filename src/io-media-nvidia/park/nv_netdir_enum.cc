/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ne_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ne_gthr_##x()
#include <string>
#include <vector>

typedef std::basic_string<unsigned short> ne_ustr;
template<> void ne_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ne_ustr &ne_ustr::append(const ne_ustr &s);

struct CNvUnicode : ne_ustr {
    CNvUnicode() {}
    CNvUnicode(const CNvUnicode &o, unsigned n = (unsigned)-1);
    CNvUnicode &operator=(const CNvUnicode &o);
    CNvUnicode &AppendLatin1(const char *s);
};

struct CNvNetDirectoryFindEntry {
    unsigned m_attr;
    CNvUnicode m_name;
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
};

struct CNvDirectory {
    static int MatchExtension(const NvEnumRequest &req, const CNvUnicode &name);
};

struct CNvSpecialFolders {
    static int PrependServerAddressToPath(CNvUnicode &path, const unsigned &server);
};

template<> std::vector<CNvNetDirectoryFindEntry>::iterator
std::vector<CNvNetDirectoryFindEntry>::erase(std::vector<CNvNetDirectoryFindEntry>::iterator,
                                             std::vector<CNvNetDirectoryFindEntry>::iterator);
template<> void std::vector<NvEnumResult>::_M_insert_aux(std::vector<NvEnumResult>::iterator, const NvEnumResult &);

__asm__(".set _ZN10CNvUnicodeC1ERKS_j, FUN_080b7040\n"
        ".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZN10CNvUnicode12AppendLatin1EPKc, FUN_080b7360\n"
        ".set _ZNSbItSt11char_traitsItESaItEE6appendERKS2_, FUN_080b9a20\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8\n"
        ".set _ZN12CNvDirectory14MatchExtensionERK13NvEnumRequestRK10CNvUnicode, FUN_08173f60\n"
        ".set _ZN17CNvSpecialFolders26PrependServerAddressToPathER10CNvUnicodeRKj, FUN_08271740\n"
        ".set _ZNSt6vectorI24CNvNetDirectoryFindEntrySaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_08244dc0\n"
        ".set _ZNSt6vectorI12NvEnumResultSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_0822fba0");

extern const char ne_slash[] __asm__("s_082beeac");

static inline int NV_SUCCEEDED(int r) { return r >= 0; }

struct CNvNetDirectory {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual int FindFirst(const CNvUnicode &path, unsigned &count, std::vector<CNvNetDirectoryFindEntry> &entries);
    virtual int FindNext(unsigned &count, std::vector<CNvNetDirectoryFindEntry> &entries);
    int pad[6];
    unsigned m_server;
    int EnumDirectory(const CNvUnicode &path, NvEnumRequest &req, std::vector<NvEnumResult> &results);
};

__asm__(".global FUN_08237500\n.set FUN_08237500, _ZN15CNvNetDirectory13EnumDirectoryERK10CNvUnicodeR13NvEnumRequestRSt6vectorI12NvEnumResultSaIS6_EE");

int CNvNetDirectory::EnumDirectory(const CNvUnicode &path, NvEnumRequest &req, std::vector<NvEnumResult> &results)
{
    std::vector<CNvNetDirectoryFindEntry> entries;
    CNvUnicode p(path);
    CNvSpecialFolders::PrependServerAddressToPath(p, m_server);
    unsigned count = 64;
    int r = FindFirst(p, count, entries);
    NvEnumResult item;
    bool more = true;
    while (NV_SUCCEEDED(r) && more) {
        for (unsigned i = 0; i < entries.size(); i++) {
            if (req.cancel && *req.cancel)
                return 0x8000000a;
            if (entries[i].m_attr == 2 && __builtin_expect(!req.hidden && entries[i].m_attr == 2, 0))
                continue;
            if (req.fullPath) {
                item.name = path;
                item.name.AppendLatin1(ne_slash);
                item.name.append(entries[i].m_name);
            } else {
                item.name = entries[i].m_name;
            }
            if (entries[i].m_attr == 0) {
                item.isDir = 1;
                if (req.dirs)
                    results.push_back(item);
            } else if (entries[i].m_attr == 1) {
                item.isDir = 0;
                if (NV_SUCCEEDED(CNvDirectory::MatchExtension(req, entries[i].m_name))) {
                    if (req.files)
                        results.push_back(item);
                    req.fileCount++;
                }
            }
        }
        entries.clear();
        if (count < 64)
            more = false;
        else
            r = FindNext(count, entries);
            __asm__ ("" : "+r" (r));
    }
    return 0;
}
