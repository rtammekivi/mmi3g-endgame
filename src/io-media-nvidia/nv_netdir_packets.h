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
struct CNvBinarySerializer : INvSerializer, virtual nd_vb {
    void s0() {}
    ~CNvBinarySerializer() {}
};

struct nd_packet : INvNetDirectoryPacket {
    void p0() {}
    void p1() {}
    void p2() {}
};

struct CNvNetDirectoryBasicCommand : nd_packet {
    nd_ustr name;
    CNvBinarySerializer ser;
};

template <class T> void nd_mk(void *p) { new (p) T; }
