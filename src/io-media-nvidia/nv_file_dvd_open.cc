/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN8CFileDvd2f0EPKc=d_0837d0b0 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>
#include <map>

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

gx_ustr *gx_from_utf8(gx_ustr *s, const char *c) __asm__("FUN_080b7640");
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

struct sv_vec;
struct gu_fd_file;
struct gu_path {
    long open_file(gu_fd_file **out);
};
__asm__(".set _ZN7gu_path9open_fileEPP10gu_fd_file, FUN_080a8b00");

int sv_get(sv_vec **p) __asm__("FUN_080acb00");
int sv_open(sv_vec *v, const gx_ustr &name, gu_path **out) __asm__("FUN_080ae3e0");

struct IFile {
    virtual ~IFile() {}
    virtual int f0(const char *path) = 0;
};

struct UdfInfo;

struct CNvUdf {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int p8() = 0;
    };
    int ReadVds(UdfInfo *info);
    char d[0x48];
};
__asm__(".set _ZN6CNvUdf7ReadVdsEP7UdfInfo, FUN_0817fe60");

struct INvRc {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
};

template <class T> struct NvPtr {
    T *m_pT;
    void Release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct DvdEntry {
    char d[288 - 4];
};

struct UdfInfo {
    int x;
};

class CFileDvd : public IFile, CNvUdf::ICallback {
public:
    int f0(const char *path);
    int p8();

private:
    void *m_css;
    std::string m_path;
    NvPtr<INvRc> m_x10;
    NvPtr<INvRc> m_x14;
    gu_path *m_x18;
    int m_x1c;
    int m_x20[2];
    long long m_x28;
    std::map<int, DvdEntry> m_map;
    CNvUdf m_udf;
    int m_x84;
    UdfInfo m_info;
};

__asm__(".set _ZNSt8_Rb_treeIiSt4pairIKi8DvdEntryESt10_Select1stIS3_ESt4lessIiESaIS3_EE8_M_eraseEPSt13_Rb_tree_nodeIS3_E, FUN_08197da0");
__asm__(".global FUN_08195d40\n.set FUN_08195d40, _ZN8CFileDvd2f0EPKc");

int CFileDvd::f0(const char *path)
{
    int ret;
    if (m_x18 == 0) {
        sv_vec *v;
        ret = sv_get(&v);
        if (ret < 0)
            return ret;
        {
            gx_ustr s;
            gx_ustr *n = gx_from_utf8(&s, path);
            ret = sv_open(v, *n, &m_x18);
        }
        if (__builtin_expect(ret < 0, 1))
            return ret;
    }
    INvRc **pp = &m_x14.m_pT;
    if (*pp == 0) {
        ret = m_x18->open_file((gu_fd_file **)pp);
        if (__builtin_expect(ret < 0, 1))
            return ret;
    }
    m_x28 = 0;
    m_map.clear();
    ret = m_udf.ReadVds(&m_info);
    if (ret != 0) {
        m_x14.Release();
        return ret;
    }
    m_path = path;
    return 0;
}
