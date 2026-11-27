/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 memset=0x08045954 */

extern "C" void *memset(void *, int, unsigned int) throw();

extern void *const gb_dec_vt[] __asm__("gb_dec_vt");
__asm__(".set gb_dec_vt, 0x082bafb4");

struct gb_state {
    char d[0x1e24];
    void Clear();
};

struct gb_mem {
    int x[3];
    ~gb_mem();
};

struct gb_dec {
    gb_dec();
    void *const *vt;
    gb_mem x4;
    gb_state st;
};

gb_dec *gb_create(void) __asm__("FUN_081db3c0");
gb_dec *gb_create(void)
{
    return new gb_dec;
}

void gb_state::Clear()
{
    memset(this, 0, sizeof(*this));
}

gb_dec::gb_dec()
{
    vt = gb_dec_vt;
    memset(&st, 0, sizeof(st));
}

__asm__(".set FUN_081db4a0, _ZN8gb_state5ClearEv");
__asm__(".set FUN_081db4c0, _ZN6gb_decC2Ev");
__asm__(".set FUN_081db500, _ZN6gb_decC1Ev");
