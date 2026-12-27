/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSsC1ERKSs=0x080451c8 _ZNSs6appendEPKcj=0x08045e70 _ZNSs6assignERKSs=0x080453e4 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 __cxa_call_unexpected=0x08045228 fprintf=0x0804557c */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>
#include <vector>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];

struct CNvUnicode {
    ustr s;
};

typedef std::vector<CNvUnicode> cr_names;
template<> cr_names &cr_names::operator=(const cr_names &);

static inline bool nv_failed(int r) { return r < 0; }

struct INvBuffer;

struct cr_link {
    void *vt;
    int x4;
    INvBuffer *buf;
};

int cr_link_open(cr_link *l, unsigned id) __asm__("FUN_08232fa0");
int cr_link_call(cr_link *l, unsigned id) __asm__("FUN_08232c20");
int cr_resolve_u(const CNvUnicode &name, CNvUnicode &s, unsigned *id) __asm__("FUN_08270ec0");
int cr_local_shares(int kind, cr_names &out) __asm__("FUN_08272760");

struct CNvSpecialFolders {
    static int PrependServerAddressToPath(CNvUnicode &path, const unsigned &server) __asm__("FUN_08271740");
};

class INvSerializer {
public:
    virtual ~INvSerializer() {}
    virtual int PutU32(unsigned v, unsigned char *p) = 0;
};

class CNvBinarySerializer : public virtual INvSerializer {
public:
    virtual int PutU32(unsigned v, unsigned char *p);
};

struct INvNetDirectoryPacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct CNvNetDirectorySharedFolderRequest : INvNetDirectoryPacket {
    int kind;
    CNvBinarySerializer ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectorySharedFolderResponse : INvNetDirectoryPacket {
    int result;
    cr_names names;
    CNvBinarySerializer ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int cr_req_shares(cr_link *l, int kind, const CNvUnicode &n, cr_names &out) __asm__("FUN_08243e40");
int cr_req_shares(cr_link *const l, int kind, const CNvUnicode &n, cr_names &out)
{
    CNvUnicode s;
    unsigned id = 0;
    cr_resolve_u(n, s, &id);
    if (id == 0)
        return cr_local_shares(kind, out);
    int r = cr_link_open(l, id);
    if (__builtin_expect(nv_failed(r), 1))
        return r;
    {
        CNvNetDirectorySharedFolderRequest q;
        CNvNetDirectorySharedFolderResponse v;
        q.kind = kind;
        q.Serialize(l->buf);
        r = cr_link_call(l, id);
        if (__builtin_expect(nv_failed(r), 1))
            return r;
        v.Deserialize(l->buf);
        out = v.names;
        for (unsigned i = 0; i < out.size(); i++)
            CNvSpecialFolders::PrependServerAddressToPath(out[i], id);
        return v.result;
    }
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
".set _ZNSt6vectorI10CNvUnicodeSaIS0_EEaSERKS2_, FUN_082453c0\n"
".set _ZTV13INvSerializer, 0x082b5f44 - 8\n"
".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 20\n"
".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8\n"
".set _ZTV34CNvNetDirectorySharedFolderRequest, 0x082c17fc - 8\n"
".set _ZTV35CNvNetDirectorySharedFolderResponse, 0x082c17e0 - 8");
