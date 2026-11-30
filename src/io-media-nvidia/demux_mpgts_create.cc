/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

struct CDemuxBase {
    char pad[0x80];
};

struct CDemuxMpgTs : CDemuxBase {
    char pad80[0x194];
    CDemuxMpgTs();
};

__asm__(".set _ZN11CDemuxMpgTsC1Ev, FUN_080e8f80");

int demux_mpgts_create(CDemuxBase **out) __asm__("FUN_080ea780");
int demux_mpgts_create(CDemuxBase **out)
{
    *out = new (std::nothrow) CDemuxMpgTs;
    if (!*out)
        return 0x80000010;
    return 0;
}
