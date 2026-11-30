/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct dp_buf {
    virtual ~dp_buf() {}
    virtual void key();
    char d[28];
    dp_buf(int o, unsigned char *buf, unsigned start, unsigned size) throw(int);
};
__asm__(".set _ZN6dp_bufC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV6dp_buf, 0x082b836c - 8");

struct dp_pci {
    void load(dp_buf *p) throw(int) __asm__("FUN_0826c480");
};

struct dp_dsi {
    void load(dp_buf *p) throw(int) __asm__("FUN_0826d680");
};

struct dp_ctx {
    char pad[0x81c8];
    dp_pci pci;
    char pad81c9[0x8520 - 0x81c9];
    dp_dsi dsi;
    char pad8521[0x8760 - 0x8521];
    dp_dsi dsi2;
};

void dp_notify(dp_ctx *c, int n, int flag) __asm__("FUN_082043a0");

int dp_load_pci(dp_ctx *c, unsigned char *buf) __asm__("FUN_08200d00");
int dp_load_dsi(dp_ctx *c, unsigned char *buf) __asm__("FUN_08200e40");
int dp_load_dsi2(dp_ctx *c, unsigned char *buf) __asm__("FUN_08200f80");

int dp_load_pci(dp_ctx *const c, unsigned char *buf)
{
    try {
        dp_buf b(0, buf, 45, 0x800);
        c->pci.load(&b);
    } catch (int e) {
        return e;
    }
    dp_notify(c, 1, 1);
    return 0;
}

int dp_load_dsi(dp_ctx *const c, unsigned char *buf)
{
    try {
        dp_buf b(0, buf, 0x407, 0x800);
        c->dsi.load(&b);
    } catch (int e) {
        return e;
    }
    return 0;
}

int dp_load_dsi2(dp_ctx *const c, unsigned char *buf)
{
    try {
        dp_buf b(0, buf, 0x407, 0x800);
        c->dsi2.load(&b);
    } catch (int e) {
        return e;
    }
    return 0;
}
