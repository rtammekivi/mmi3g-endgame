/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

struct INvAvSync {
    char pad[292];
};

struct CNvAvSyncTi : INvAvSync {
    CNvAvSyncTi();
};

__asm__(".set _ZN11CNvAvSyncTiC1Ev, FUN_08178cc0");
__asm__(".global FUN_08179f40\n.set FUN_08179f40, _Z14NvAvSyncCreatePP9INvAvSync");

int NvAvSyncCreate(INvAvSync **out)
{
    if (!out)
        return 0x8000000e;
    INvAvSync *p = new (std::nothrow) CNvAvSyncTi;
    *out = p;
    return p ? 0 : 0x80000010;
}
