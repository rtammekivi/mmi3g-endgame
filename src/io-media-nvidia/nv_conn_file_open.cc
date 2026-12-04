/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 _ZN18CNvNetFileResponseC1Ev=0x082848e0 _ZN18CNvNetFileResponseD1Ev=0x08284940 _ZN18CNvNetFileResponse11DeserializeEP9INvBuffer=0x08284a20 _ZN21CNvNetFileOpenCommandC1Ev=0x08283480 _ZN21CNvNetFileOpenCommandD1Ev=0x08283760 _ZN21CNvNetFileOpenCommand9SerializeEP9INvBuffer=0x08283a60 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ho_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ho_gthr_##x()
#include <string>
#include <string.h>

typedef std::basic_string<unsigned short> ho_ustr;
template<> void ho_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ho_ustr::size_type ho_ustr::_S_empty_rep_storage[4];

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZN10CNvUnicode10AssignUTF8EPKc, FUN_080b7640");

struct CNvUnicode : ho_ustr {
    int AssignUTF8(const char *s);
};

struct INvBuffer;

struct INvSerializer {
    virtual void s0() = 0;
};

struct ho_sb {
};

struct CNvBinarySerializer : INvSerializer, virtual ho_sb {
    virtual void s0();
};

struct INvNetFilePacket {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileOpenCommand : INvNetFilePacket {
    CNvUnicode m_path;
    unsigned m_access;
    unsigned m_type;
    unsigned m_create;
    CNvBinarySerializer m_ser;
    CNvNetFileOpenCommand();
    virtual ~CNvNetFileOpenCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileResponse : INvNetFilePacket {
    int m_result;
    unsigned m_value;
    unsigned long long m_value64;
    CNvBinarySerializer m_ser;
    CNvNetFileResponse();
    virtual ~CNvNetFileResponse();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct ho_cache {
    unsigned avail;
    unsigned off;
    int Reset() throw() __asm__("FUN_08249fc0");
};

struct INvNetFile {
    static int ParseRemotePath(const char *path, unsigned &port, std::string &host);
};

__asm__(".set _ZN10INvNetFile15ParseRemotePathEPKcRjRSs, FUN_08183080\n"
        ".set _ZN21CNvNetFileOpenCommandC1Ev, FUN_08283480");

struct ho_vb {
};

struct ho_conn : virtual ho_vb {
    char x4[20];
    INvBuffer *buf;
    int dev;
    ho_cache cache;
    char x40[8];
    long long pos;
    long long size;
    int f64;
    int f68;
    int f72;
    int open;
    char x80[8];
    std::string path;
    unsigned type;
    unsigned access;
};

int ho_conn_call(ho_conn *c) __asm__("FUN_08247600");

static inline bool ho_failed(int r) { return r < 0; }

int ho_conn_open(ho_conn *c, const char *path, unsigned type, unsigned access) __asm__("FUN_082495c0");
int ho_conn_open(ho_conn *const c, const char *path, unsigned type, unsigned access)
{
    c->path = path;
    c->type = type;
    c->access = access;
    std::string host;
    unsigned port;
    if (__builtin_expect(!INvNetFile::ParseRemotePath(path, port, host), 0))
        return 0x8000000a;
    c->f72 = access == 0;
    c->f64 = access != 2;
    CNvNetFileOpenCommand cmd;
    CNvNetFileResponse resp;
    cmd.m_path.AssignUTF8(host.c_str());
    cmd.m_access = access;
    cmd.m_type = type;
    cmd.Serialize(c->buf);
    int r = ho_conn_call(c);
    if (__builtin_expect(ho_failed(r), 1))
        return r;
    resp.Deserialize(c->buf);
    c->size = resp.m_value64;
    c->open = resp.m_result >= 0;
    c->cache.Reset();
    return resp.m_result;
}
