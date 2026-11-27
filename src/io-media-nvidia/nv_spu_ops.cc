/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct FpSpu {
    char pad[0xc0];
    int active;
};

int fp_spu_base_open(FpSpu *s, int a) __asm__("FUN_080e1140");
int fp_spu_base_close(FpSpu *s) __asm__("FUN_080e1180");

int fp_spu_open(FpSpu *s, int active, int a) __asm__("FUN_081930a0");
int fp_spu_open(FpSpu *s, int active, int a)
{
    s->active = active;
    int err = fp_spu_base_open(s, a);
    if (NV_FAILED(err)) {
        s->active = 0;
        return err;
    }
    return 0;
}

int fp_spu_close(FpSpu *s) __asm__("FUN_081930e0");
int fp_spu_close(FpSpu *s)
{
    int r = fp_spu_base_close(s);
    s->active = 0;
    return r;
}
