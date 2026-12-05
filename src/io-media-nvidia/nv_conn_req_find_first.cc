/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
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
#include <string>
#include <vector>

class INvSerializer {
public:
    virtual ~INvSerializer() {}
    virtual int PutU32(unsigned v, unsigned char *p) = 0;
};

class CNvBinarySerializer : public virtual INvSerializer {
public:
    virtual int PutU32(unsigned v, unsigned char *p);
    void Put(unsigned v, unsigned char *p) __asm__("FUN_0817e320");
};

struct CNvUnicode {
    std::string s;
};

struct INvBuffer {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual unsigned Size();
    virtual unsigned char *Data();
};

struct INvSocketBase {
};

struct INvSocket : virtual INvSocketBase {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual int Send(unsigned char *p, unsigned *n, int f);
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual int WaitRead(int ms);
    virtual int WaitWrite(int ms);
};

struct INvNetDirectoryPacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct CNvNetDirectoryFindEntry {
    unsigned m_attr;
    CNvUnicode m_name;
};

template<> std::vector<CNvNetDirectoryFindEntry> &std::vector<CNvNetDirectoryFindEntry>::operator=(const std::vector<CNvNetDirectoryFindEntry> &);

struct CNvNetDirectoryFindFirstRequest : INvNetDirectoryPacket {
    CNvUnicode m_path;
    unsigned m_handle;
    CNvBinarySerializer m_ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectoryFindFirstResponse : INvNetDirectoryPacket {
    std::vector<CNvNetDirectoryFindEntry> m_entries;
    unsigned m_result;
    unsigned m_handle;
    CNvBinarySerializer m_ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};


struct CNvDirectory {
    void *vt;
    int FindFirst(const CNvUnicode &path, unsigned &handle, std::vector<CNvNetDirectoryFindEntry> &entries);
};

int cr_resolve_u(const CNvUnicode &name, CNvUnicode &s, unsigned *id) __asm__("FUN_08270ec0");

static inline bool NV_FAILED(int r) { return r < 0; }

extern const char nd_assert_msg[] __asm__("s_082beeb0");
extern const char nd_file[] __asm__("s_082beecc");
void nd_assert_fail(const char *msg, const char *file, int line) __asm__("FUN_08275ce0");

#define NV_ASSERT_SUCCEEDED(x, line)                           \
    if (NV_FAILED(x)) {                                        \
        nd_assert_fail(nd_assert_msg, nd_file, line);          \
        volatile int nd_crash = *(volatile int *)0;            \
        nd_crash;                                              \
    }

struct CNvNetDirectory {
    void *vt;
    int x4;
    INvBuffer *m_buf;
    INvSocket *m_sock;
    CNvBinarySerializer m_ser;
    CNvDirectory m_dir;
    int x24;
    int x28;
    int x32;
    int m_local;
    int Close() __asm__("FUN_08232be0");
    int Recv() __asm__("FUN_08232ae0");
    int Send()
    {
        unsigned n = m_buf->Size();
        if (__builtin_expect(m_sock->WaitWrite(3000) < 0, 1)) {
            Close();
            return 0x8000000a;
        }
        m_ser.Put(n - 4, m_buf->Data());
        return m_sock->Send(m_buf->Data(), &n, 0);
    }
    int Open(unsigned id) __asm__("FUN_08232fa0");
    int Call(unsigned id) __asm__("FUN_08232c20");
    int FindFirst(const CNvUnicode &path, unsigned &handle, std::vector<CNvNetDirectoryFindEntry> &entries);
};

int CNvNetDirectory::FindFirst(const CNvUnicode &path, unsigned &handle, std::vector<CNvNetDirectoryFindEntry> &entries)
{
    if (handle > 64)
        return 0x8000000a;
    CNvUnicode s;
    unsigned id = 0;
    cr_resolve_u(path, s, &id);
    if (id == 0) {
        m_local = 1;
        return m_dir.FindFirst(path, handle, entries);
    }
    m_local = 0;
    int r = Open(id);
    if (__builtin_expect(r < 0, 1))
        return r;
    {
        CNvNetDirectoryFindFirstRequest q;
        CNvNetDirectoryFindFirstResponse v;
        q.m_path.s = s.s;
        q.m_handle = handle;
        q.Serialize(m_buf);
        r = Call(id);
        if (__builtin_expect(r < 0, 1))
            return r;
        v.Deserialize(m_buf);
        handle = v.m_handle;
        entries = v.m_entries;
        return v.m_result;
    }
}

__asm__(".global FUN_08240660\n.set FUN_08240660, _ZN15CNvNetDirectory9FindFirstERK10CNvUnicodeRjRSt6vectorI24CNvNetDirectoryFindEntrySaIS5_EE\n"
        ".set _ZNSs20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"
        ".set _ZNSs6assignERKSs, FUN_080ba480\n"
        ".set _ZNSaIcED1Ev, FUN_08063a36\n"
        ".set _ZNSt6vectorI24CNvNetDirectoryFindEntrySaIS0_EEaSERKS2_, FUN_08244fc0\n"
        ".set _ZN12CNvDirectory9FindFirstERK10CNvUnicodeRjRSt6vectorI24CNvNetDirectoryFindEntrySaIS5_EE, FUN_0822e5a0\n"
        ".set _ZN19CNvBinarySerializerC1Ev, FUN_08245f40\n"
        ".set _ZTV13INvSerializer, 0x082b5f44 - 8\n"
        ".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 20\n"
        ".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8\n"
        ".set _ZTV31CNvNetDirectoryFindFirstRequest, 0x082c15cc - 8\n"
        ".set _ZTV32CNvNetDirectoryFindFirstResponse, 0x082c15b0 - 8");
