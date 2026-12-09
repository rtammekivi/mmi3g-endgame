/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -lsda=_ZN12CNvDirectory13GetFirstEntryERK10CNvUnicodeRjRSt6vectorI16NvDirectoryEntrySaIS5_EE=d_0837e738 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 opendir=0x080459e4 readdir=0x080453c0 closedir=0x08045d8c _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gd_gthr_##x()
#include <string>
#include <vector>
#include <dirent.h>

typedef std::basic_string<unsigned short> gd_ustr;
template<> void gd_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gd_ustr::size_type gd_ustr::_S_empty_rep_storage[4];
template<> unsigned short *gd_ustr::_Rep::_M_clone(const std::allocator<unsigned short> &, size_type);

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

struct CNvUnicode : gd_ustr {
    CNvUnicode() {}
    CNvUnicode(const CNvUnicode &o, unsigned n = (unsigned)-1);
    int ExtractUTF8(std::string &s) const;
};

struct NvDirectoryEntry {
    unsigned attr;
    CNvUnicode name;
};

typedef std::vector<NvDirectoryEntry> gd_vec;

struct gd_impl {
    DIR *dir;
    struct dirent *ent;
    std::string path;
};

struct CNvDirectory {
    gd_impl *m_p;
    int GetFirstEntry(const CNvUnicode &path, unsigned &count, gd_vec &v);
};

static inline int gd_ok(int r) { return r >= 0; }

int ExtractEntry(struct dirent *e, std::string &path, NvDirectoryEntry &out) __asm__("FUN_0822f220");

__asm__(".set _ZN10CNvUnicodeC1ERKS_j, FUN_080b7040\n"
        ".set _ZNK10CNvUnicode11ExtractUTF8ERSs, FUN_080b8820\n"
        ".set _ZNSt6vectorI16NvDirectoryEntrySaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_08230260\n"
        ".global FUN_0822e5a0\n.set FUN_0822e5a0, _ZN12CNvDirectory13GetFirstEntryERK10CNvUnicodeRjRSt6vectorI16NvDirectoryEntrySaIS5_EE");

int CNvDirectory::GetFirstEntry(const CNvUnicode &path, unsigned &count, gd_vec &v)
{
    unsigned n = 0;
    if (m_p->dir) {
        closedir(m_p->dir);
        m_p->dir = 0;
        m_p->ent = 0;
    }
    if (gd_ok(path.ExtractUTF8(m_p->path))) {
        m_p->dir = opendir(m_p->path.c_str());
        if (m_p->dir) {
            m_p->ent = readdir(m_p->dir);
            NvDirectoryEntry e;
            while (n < count && m_p->ent) {
                if (gd_ok(ExtractEntry(m_p->ent, m_p->path, e))) {
                    v.push_back(e);
                    n++;
                }
                m_p->ent = readdir(m_p->dir);
            }
            if (n < count) {
                closedir(m_p->dir);
                m_p->dir = 0;
                m_p->ent = 0;
            }
        }
    }
    count = n;
    return n ? 0 : 0x8000000a;
}
