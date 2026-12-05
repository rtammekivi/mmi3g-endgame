/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 fprintf=0x0804557c */
#include <pthread.h>
#pragma weak pthread_create
#include <bits/c++config.h>
#define __gthread_active_p cr_gthread_active_p
#include <bits/gthr.h>
#undef __gthread_active_p
static inline int __gthread_active_p(void)
{
  void *const __gthread_active_ptr = (void *) &pthread_create;
  return __gthread_active_ptr != 0;
}
#define __gthread_mutex_lock cr_mutex_lock
#define __gthread_mutex_unlock cr_mutex_unlock
inline int cr_mutex_lock(__gthread_mutex_t *mutex) __asm__("FUN_08244960");
inline int cr_mutex_lock(__gthread_mutex_t *mutex)
{
  if (__gthread_active_p ())
    return pthread_mutex_lock (mutex);
  else
    return 0;
}
inline int cr_mutex_unlock(__gthread_mutex_t *mutex) __asm__("FUN_082449a0");
inline int cr_mutex_unlock(__gthread_mutex_t *mutex)
{
  if (__gthread_active_p ())
    return pthread_mutex_unlock (mutex);
  else
    return 0;
}
#include <stdio.h>
#include <string>

typedef std::basic_string<unsigned short> nd_ustr;
template<> void nd_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

class INvSerializer {
public:
    virtual ~INvSerializer() {}
    virtual int PutU32(unsigned v, unsigned char *p) = 0;
};

class CNvBinarySerializer : public virtual INvSerializer {
public:
    virtual int PutU32(unsigned v, unsigned char *p);
};

struct CNvUnicode : nd_ustr {
    CNvUnicode() {}
    CNvUnicode &operator=(const CNvUnicode &o);
    int ExtractUTF8(std::string &s) const;
};

struct IFileCopyProgressCallback {
    virtual void f0();
    virtual void f1();
    virtual void Progress(unsigned long long done);
};

struct INvBuffer;

struct INvNetDirectoryPacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct CNvNetDirectoryGenericResponse : INvNetDirectoryPacket {
    int m_result;
    CNvBinarySerializer m_ser;
    CNvNetDirectoryGenericResponse();
    virtual ~CNvNetDirectoryGenericResponse();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectoryFileCopyRequest : INvNetDirectoryPacket {
    CNvUnicode m_src;
    CNvUnicode m_dst;
    CNvBinarySerializer m_ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectoryFileCopyResponse : CNvNetDirectoryGenericResponse {
    int GetType();
};

#define NV_STDERR ((FILE *)0x08380678)
extern const char nd_assert[] __asm__("s_082bee38");
extern const char nd_nvptr_h[] __asm__("s_082bef00");
extern const char nd_not_m_pt[] __asm__("s_082beef8");

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        if (T *p = m_pT) {
            m_pT = 0;
            p->Release();
        }
    }
    operator T *() { return m_pT; }
    T **operator&()
    {
        (!m_pT) || (fprintf(NV_STDERR, nd_assert, nd_nvptr_h, 0x6a, nd_not_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
};

struct INvFile {
    virtual void f0();
    virtual int Release();
};

struct INvFileSystem {
    virtual int Open(const char *name, int mode, int flags, INvFile **f, int x);
};

INvFileSystem *NvGetFileSystem() __asm__("FUN_08170040");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct CNvDirectory {
    static int FileCopy(const CNvUnicode &src, const CNvUnicode &dst, IFileCopyProgressCallback *cb);
};

int cr_resolve_u(const CNvUnicode &name, CNvUnicode &s, unsigned *id) __asm__("FUN_08270ec0");

struct INvDirectory {
};

struct CNvNetDirectory : virtual INvDirectory {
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
    virtual int GetFileSize(const CNvUnicode &path, unsigned long long &size);
    int x4;
    INvBuffer *m_buf;
    void *m_sock;
    int m_ser;
    int m_dir;
    int x24;
    unsigned m_server;
    int x32;
    int m_local;
    int Open(unsigned id) __asm__("FUN_08232fa0");
    int Call(unsigned id) __asm__("FUN_08232c20");
    int CopyStream(INvFile *src, INvFile *dst, IFileCopyProgressCallback *cb) __asm__("FUN_08240500");
    int FileCopy(const CNvUnicode &src, const CNvUnicode &dst, IFileCopyProgressCallback *cb);
};

int CNvNetDirectory::FileCopy(const CNvUnicode &src, const CNvUnicode &dst, IFileCopyProgressCallback *cb)
{
    CNvUnicode s1;
    CNvUnicode s2;
    unsigned id1 = 0;
    unsigned id2 = 0;
    cr_resolve_u(src, s1, &id1);
    cr_resolve_u(dst, s2, &id2);
    if (id1 == 0 && id2 == 0)
        return CNvDirectory::FileCopy(src, dst, cb);
    if (id1 == id2) {
        int r = Open(id1);
        if (__builtin_expect(r < 0, 1))
            return r;
        if (cb)
            cb->Progress(0);
        CNvNetDirectoryFileCopyRequest q;
        CNvNetDirectoryFileCopyResponse v;
        unsigned long long size;
        q.m_src = s1;
        q.m_dst = s2;
        q.Serialize(m_buf);
        int r2 = Call(m_server);
        if (__builtin_expect(r2 < 0, 1))
            return r2;
        v.Deserialize(m_buf);
        if (cb) {
            size = 0;
            GetFileSize(src, size);
            cb->Progress(size);
        }
        return v.m_result;
    }
    {
        NvPtr<INvFile> fsrc;
        NvPtr<INvFile> fdst;
        std::string nsrc;
        std::string ndst;
        src.ExtractUTF8(nsrc);
        dst.ExtractUTF8(ndst);
        int r1 = NvGetFileSystem()->Open(nsrc.c_str(), 0, 0, &fsrc, 1);
        int r2 = NvGetFileSystem()->Open(ndst.c_str(), 0, 1, &fdst, 1);
        if (NV_SUCCEEDED(r1) && NV_SUCCEEDED(r2))
            return CopyStream(fsrc, fdst, cb);
        return 0x8000000a;
    }
}

__asm__(".global FUN_08241be0\n.set FUN_08241be0, _ZN15CNvNetDirectory8FileCopyERK10CNvUnicodeS2_P25IFileCopyProgressCallback\n"
        ".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZNK10CNvUnicode11ExtractUTF8ERSs, FUN_080b8820\n"
        ".set _ZNSaItED1Ev, FUN_08063a36\n"
        ".set _ZN12CNvDirectory8FileCopyERK10CNvUnicodeS2_P25IFileCopyProgressCallback, FUN_0822d3a0\n"
        ".set _ZN19CNvBinarySerializerC1Ev, FUN_08245f40\n"
        ".set _ZN19CNvBinarySerializerD1Ev, FUN_0817e680\n"
        ".set _ZTV13INvSerializer, 0x082b5f44 - 8\n"
        ".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 20\n"
        ".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8\n"
        ".set _ZTV30CNvNetDirectoryFileCopyRequest, 0x082c163c - 8\n"
        ".set _ZTV31CNvNetDirectoryFileCopyResponse, 0x082c1620 - 8");
