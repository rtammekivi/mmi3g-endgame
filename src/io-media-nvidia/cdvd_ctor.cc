/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_uop_iface.h"

namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

struct CDvdImpl {
    CDvdImpl(CDvdImpl *self, void *a, int b);
    ~CDvdImpl();
    int Call(NvmDvd::UopMsg *m);
    char d[0x1680c];
};

struct CDvd : CUopEncoder, INvDvdNavObject {
    int u0();
    CDvd(void *a, int b);
    ~CDvd();
    int Call(NvmDvd::UopMsg *m);
    void *Self();
    CDvdImpl m_impl;
};

__asm__(".set _ZTVN6NvmDvd4IUopE, 0x082b2d88");
__asm__(".set _ZTV15INvDvdNavObject, 0x082b2d74");
__asm__(".set _ZTV11CUopEncoder, 0x082bb38c");
__asm__(".set _ZTV4CDvd, 0x082b2c10");
__asm__(".set _ZN8CDvdImplC1EPS_Pvi, FUN_081f8940");
__asm__(".set _ZN8CDvdImplD1Ev, FUN_081f9a40");
__asm__(".set _ZN8CDvdImpl4CallEPN6NvmDvd6UopMsgE, FUN_081fb580");
__asm__(".global FUN_0812c380\n.set FUN_0812c380, _ZN4CDvdD1Ev");
__asm__(".global FUN_0812c460\n.set FUN_0812c460, _ZN4CDvdD0Ev");
__asm__(".global FUN_0812c560\n.set FUN_0812c560, _ZN4CDvd4SelfEv");
__asm__(".global FUN_0812bfa0\n.set FUN_0812bfa0, _Z11cdvd_createPviPP15INvDvdNavObject");

int cdvd_create(void *a, int b, INvDvdNavObject **out)
{
    if (!out)
        return 0x8000000e;
    *out = new (std::nothrow) CDvd(a, b);
    return *out ? 0 : 0x80000010;
}

CDvd::CDvd(void *a, int b) : m_impl(&m_impl, a, b)
{
}

CDvd::~CDvd()
{
}

void *CDvd::Self()
{
    return this;
}

int CDvd::Call(NvmDvd::UopMsg *m)
{
    return m_impl.Call(m);
}

int cdvd_video_coding(const unsigned short *p)
{
    return (*p >> 14) & 3;
}
