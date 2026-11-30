#include <pthread.h>
#pragma weak pthread_create
static inline int nd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nd_gthr_##x()
#include <string>
#include <vector>
#include <new>

typedef std::basic_string<unsigned short> nd_ustr;
template<> void nd_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
__asm__(".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV27CNvNetDirectoryBasicCommand, 0x082c1930 - 8");

struct INvSerializer {
    virtual void s0() = 0;
    virtual ~INvSerializer() {}
};

struct INvNetDirectoryPacket {
    virtual void p0() = 0;
    virtual void p1() = 0;
    virtual void p2() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct nd_vb {
};

#define ND_SER struct Ser : INvSerializer, virtual nd_vb { void s0() {} ~Ser() {} }

struct nd_packet : INvNetDirectoryPacket {
    void p0() {}
    void p1() {}
    void p2() {}
};

struct CNvNetDirectoryBasicCommand : INvNetDirectoryPacket {
    void p0() {}
    void p1() {}
    void p2() {}
    nd_ustr name;
    ND_SER ser;
};

struct CNvNetDirectoryCreateTreeRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryDeleteTreeRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryCleanPathRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryExistsRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryIsFileRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryIsDirectoryRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryBoolResponse : nd_packet {
    int r;
    int v;
    ND_SER ser;
};

#define ND_VTABLE(C, L) extern char nd_vt_##C[] __asm__("_ZTV" #L #C); \
    template <int N> void *nd_ref_##C() { return nd_vt_##C; } \
    template void *nd_ref_##C<0>();

struct nd_file_info {
    nd_ustr name;
    nd_ustr path;
    unsigned info[4];
};

struct nd_entry {
    nd_ustr name;
    unsigned attr;
};

struct CNvNetDirectoryEnumDirectoryRequest : nd_packet {
    bool m_files;
    bool m_dirs;
    bool m_hidden;
    bool m_system;
    bool m_recurse;
    bool m_sort;
    unsigned m_max;
    unsigned m_pad;
    std::vector<std::string> m_filters;
    nd_ustr m_path;
    ND_SER m_ser;
};

struct CNvNetDirectoryEnumDirectoryResponse : nd_packet {
    unsigned w[9];
    std::vector<std::string> m_filters;
    std::vector<nd_entry> m_entries;
    ND_SER m_ser;
};

struct CNvNetDirectorySharedFolderResponse : nd_packet {
    int m_result;
    std::vector<nd_ustr> m_names;
    ND_SER m_ser;
};

struct CNvNetDirectoryGenericResponse : nd_packet {
    int m_result;
    ND_SER m_ser;
    virtual ~CNvNetDirectoryGenericResponse();
};
__asm__(".set _ZN30CNvNetDirectoryGenericResponseD2Ev, FUN_08276700");

struct CNvNetDirectoryFileInfoRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryFileInfoResponse : nd_packet {
    int m_result;
    nd_file_info m_info;
    ND_SER m_ser;
};
struct CNvNetDirectoryFileSizeRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryFileModificationTimeRequest : nd_packet {
    nd_file_info m_info;
    nd_ustr m_path;
    ND_SER m_ser;
};
struct CNvNetDirectoryFileModificationTimeResponse : CNvNetDirectoryGenericResponse {
};
struct CNvNetDirectoryCreatePathRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryCreatePathResponse : CNvNetDirectoryGenericResponse {
};
struct CNvNetDirectoryDeletePathRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryDeletePathResponse : CNvNetDirectoryGenericResponse {
};
struct CNvNetDirectoryExpandPathResponse : nd_packet {
    int m_result;
    nd_ustr m_path;
    ND_SER m_ser;
};
struct CNvNetDirectoryDeleteFileRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryDeleteFileResponse : CNvNetDirectoryGenericResponse {
};
struct CNvNetDirectoryFileCopyResponse : CNvNetDirectoryGenericResponse {
};
struct CNvNetDirectoryFindFirstRequest : nd_packet {
    nd_ustr m_pattern;
    unsigned m_flags;
    ND_SER m_ser;
};
