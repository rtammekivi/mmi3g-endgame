/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ned_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ned_gthr_##x()
#include <vector>
#include <string>

__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 8");
__asm__(".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");

#define NETDIR_MAGIC 0x4e455444
#define NETDIR_EFAIL ((int)0x8000000a)

typedef std::basic_string<unsigned short> CNvUString;
template<> void CNvUString::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8");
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
    void PutCString(const std::string &s, unsigned char *p) __asm__("FUN_0817e460");
    void GetCString(std::string &s, const unsigned char *p) __asm__("FUN_0817e640");
    ~CNvBinarySerializer() {}
};

struct ed_vb {
};

struct INvNetDirectoryPacket : virtual ed_vb {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

typedef std::vector<std::string> CNvStrings;
template<> void CNvStrings::_M_fill_insert(iterator pos, size_type n, const std::string &x);
template<> CNvStrings::iterator CNvStrings::erase(iterator first, iterator last);
__asm__(".set _ZNSt6vectorISsSaISsEE14_M_fill_insertEN9__gnu_cxx17__normal_iteratorIPSsS1_EEjRKSs, FUN_080c51a0");
__asm__(".set _ZNSt6vectorISsSaISsEE5eraseEN9__gnu_cxx17__normal_iteratorIPSsS1_EES5_, FUN_080bdca0");

struct CNvNetDirectoryEnumDirectoryRequest : INvNetDirectoryPacket {
    bool m_files;
    bool m_dirs;
    bool m_hidden;
    bool m_system;
    bool m_recurse;
    bool m_sort;
    unsigned m_max;
    unsigned m_pad;
    CNvStrings m_filters;
    CNvUString m_path;
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int CNvNetDirectoryEnumDirectoryRequest::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    m_ser.PutU32(NETDIR_MAGIC, p + 4);
    m_ser.PutU32(GetType(), p + 8);
    unsigned off = 12;
    unsigned n = m_path.length() * 2;
    m_ser.PutUString(m_path, p + off);
    off += n;
    off += 4;
    m_ser.PutU32(m_files, p + off);
    off += 4;
    m_ser.PutU32(m_dirs, p + off);
    off += 4;
    m_ser.PutU32(m_hidden, p + off);
    off += 4;
    m_ser.PutU32(m_system, p + off);
    off += 4;
    m_ser.PutU32(m_recurse, p + off);
    off += 4;
    m_ser.PutU32(m_sort, p + off);
    off += 4;
    m_ser.PutU32(m_max, p + off);
    off += 4;
    m_ser.PutU32(m_filters.size(), p + off);
    off += 4;
    for (unsigned i = 0; i < m_filters.size(); i++) {
        m_ser.PutCString(m_filters[i], p + off);
        off += m_filters[i].length() + 1;
    }
    b->SetSize(off);
    return 0;
}

int CNvNetDirectoryEnumDirectoryRequest::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    unsigned off;
    if (p == 0)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    off = 8;
    m_ser.GetUString(m_path, p + off);
    unsigned n = m_path.length() * 2;
    off += n;
    off += 4;
    m_files = m_ser.GetU32(p + off);
    off += 4;
    m_dirs = m_ser.GetU32(p + off);
    off += 4;
    m_hidden = m_ser.GetU32(p + off);
    off += 4;
    m_system = m_ser.GetU32(p + off);
    off += 4;
    m_recurse = m_ser.GetU32(p + off);
    off += 4;
    m_sort = m_ser.GetU32(p + off);
    off += 4;
    m_max = m_ser.GetU32(p + off);
    off += 4;
    unsigned count = m_ser.GetU32(p + off);
    off += 4;
    m_filters.resize(count);
    for (unsigned i = 0; i < m_filters.size(); i++) {
        m_ser.GetCString(m_filters[i], p + off);
        off += m_filters[i].length() + 1;
    }
    return 0;
}

int CNvNetDirectoryEnumDirectoryRequest::GetType()
{
    return 8;
}

struct ed_entry {
    CNvUString name;
    bool attr;
};

typedef std::vector<ed_entry> ed_entries;
template<> void ed_entries::_M_fill_insert(iterator pos, size_type n, const ed_entry &x);
template<> ed_entries::iterator ed_entries::erase(iterator first, iterator last);
__asm__(".set _ZNSt6vectorI8ed_entrySaIS0_EE14_M_fill_insertEN9__gnu_cxx17__normal_iteratorIPS0_S2_EEjRKS0_, FUN_08280200");
__asm__(".set _ZNSt6vectorI8ed_entrySaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_08280000");

struct CNvNetDirectoryEnumDirectoryResponse : INvNetDirectoryPacket {
    int m_result;
    bool m_files;
    bool m_dirs;
    bool m_hidden;
    bool m_system;
    bool m_recurse;
    bool m_sort;
    unsigned m_max;
    unsigned m_pad;
    CNvStrings m_filters;
    std::vector<ed_entry> m_entries;
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int CNvNetDirectoryEnumDirectoryResponse::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    m_ser.PutU32(NETDIR_MAGIC, p + 4);
    m_ser.PutU32(GetType(), p + 8);
    m_ser.PutU32(m_result, p + 12);
    m_ser.PutU32(m_files, p + 16);
    m_ser.PutU32(m_dirs, p + 20);
    m_ser.PutU32(m_hidden, p + 24);
    m_ser.PutU32(m_system, p + 28);
    m_ser.PutU32(m_recurse, p + 32);
    m_ser.PutU32(m_sort, p + 36);
    m_ser.PutU32(m_max, p + 40);
    m_ser.PutU32(m_filters.size(), p + 44);
    unsigned off = 48;
    for (unsigned i = 0; i < m_filters.size(); i++) {
        m_ser.PutCString(m_filters[i], p + off);
        off += m_filters[i].length() + 1;
    }
    unsigned n = m_entries.size();
    m_ser.PutU32(n, p + off);
    off += 4;
    for (unsigned i = 0; i < n; i++) {
        m_ser.PutUString(m_entries[i].name, p + off);
        off += m_entries[i].name.length() * 2;
        off += 4;
        m_ser.PutU32(m_entries[i].attr, p + off);
        off += 4;
    }
    b->SetSize(off);
    return 0;
}

int CNvNetDirectoryEnumDirectoryResponse::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    unsigned off;
    if (p == 0)
        return NETDIR_EFAIL;
    if (m_ser.GetU32(p) != NETDIR_MAGIC)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_result = m_ser.GetU32(p + 8);
    m_files = m_ser.GetU32(p + 12);
    m_dirs = m_ser.GetU32(p + 16);
    m_hidden = m_ser.GetU32(p + 20);
    m_system = m_ser.GetU32(p + 24);
    m_recurse = m_ser.GetU32(p + 28);
    m_sort = m_ser.GetU32(p + 32);
    m_max = m_ser.GetU32(p + 36);
    unsigned count = m_ser.GetU32(p + 40);
    off = 44;
    m_filters.resize(count);
    for (unsigned i = 0; i < m_filters.size(); i++) {
        m_ser.GetCString(m_filters[i], p + off);
        off += m_filters[i].length() + 1;
    }
    unsigned n = m_ser.GetU32(p + off);
    off += 4;
    m_entries.resize(n);
    for (unsigned i = 0; i < n; i++) {
        m_ser.GetUString(m_entries[i].name, p + off);
        off += m_entries[i].name.length() * 2;
        off += 4;
        m_entries[i].attr = m_ser.GetU32(p + off);
        off += 4;
    }
    return 0;
}

int CNvNetDirectoryEnumDirectoryResponse::GetType()
{
    return 9;
}
