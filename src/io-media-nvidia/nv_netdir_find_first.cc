/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nfs_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nfs_gthr_##x()
#include <vector>
#include <string>

__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 8");
__asm__(".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");

#define NETDIR_MAGIC 0x4e455444
#define NETDIR_EFAIL ((int)0x8000000a)

typedef std::basic_string<unsigned short> CNvUString;
template<> CNvUString::~basic_string();
__asm__(".set _ZNSbItSt11char_traitsItESaItEED1Ev, FUN_08062e24");

struct INvBufferBase {
};

struct INvBuffer : virtual INvBufferBase {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual unsigned char *Data();
    virtual void b9();
    virtual void b10();
    virtual int SetSize(unsigned n);
};

struct INvSerializer {
    virtual void s0() = 0;
    ~INvSerializer() {}
};

struct CNvBinarySerializer : INvSerializer {
    virtual void s0();
    void PutU32(unsigned v, unsigned char *p) __asm__("FUN_0817e320");
    void PutUString(const CNvUString &s, unsigned char *p) __asm__("FUN_0817e3e0");
    unsigned GetU32(const unsigned char *p) __asm__("FUN_0817e4e0");
    void GetUString(CNvUString &s, const unsigned char *p) __asm__("FUN_0817e5a0");
    ~CNvBinarySerializer() {}
};

struct INvNetDirectoryPacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct CNvNetDirectoryFindEntry {
    unsigned m_attr;
    CNvUString m_name;
};

typedef std::vector<CNvNetDirectoryFindEntry> CNvNetDirectoryFindEntries;
template<> void CNvNetDirectoryFindEntries::_M_fill_insert(iterator pos, size_type n, const CNvNetDirectoryFindEntry &x);
template<> CNvNetDirectoryFindEntries::iterator CNvNetDirectoryFindEntries::erase(iterator first, iterator last);
__asm__(".set _ZNSt6vectorI24CNvNetDirectoryFindEntrySaIS0_EE14_M_fill_insertEN9__gnu_cxx17__normal_iteratorIPS0_S2_EEjRKS0_, FUN_08281060");
__asm__(".set _ZNSt6vectorI24CNvNetDirectoryFindEntrySaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_08244dc0");
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8");

struct CNvNetDirectoryFindFirstResponse : INvNetDirectoryPacket {
    CNvNetDirectoryFindEntries m_entries;
    unsigned m_handle;
    union {
        int m_result;
    };
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
};

int CNvNetDirectoryFindFirstResponse::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    m_ser.PutU32(NETDIR_MAGIC, p + 4);
    m_ser.PutU32(GetType(), p + 8);
    m_ser.PutU32(m_handle, p + 12);
    m_ser.PutU32(m_result, p + 16);
    m_ser.PutU32(m_entries.size(), p + 20);
    unsigned off = 24;
    for (unsigned i = 0; i < m_entries.size(); i++) {
        m_ser.PutU32(m_entries[i].m_attr, p + off);
        off += 4;
        m_ser.PutUString(m_entries[i].m_name, p + off);
        off += m_entries[i].m_name.length() * 2 + 4;
    }
    b->SetSize(off);
    return 0;
}

int CNvNetDirectoryFindFirstResponse::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    unsigned off;
    if (p == 0)
        return NETDIR_EFAIL;
    if (m_ser.GetU32(p) != NETDIR_MAGIC)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_handle = m_ser.GetU32(p + 8);
    m_result = m_ser.GetU32(p + 12);
    unsigned n = m_ser.GetU32(p + 16);
    off = 20;
    m_entries.resize(n);
    for (unsigned i = 0; i < n; i++) {
        m_entries[i].m_attr = m_ser.GetU32(p + off);
        off += 4;
        m_ser.GetUString(m_entries[i].m_name, p + off);
        off += m_entries[i].m_name.length() * 2 + 4;
    }
    return 0;
}
