/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct FpSpuOut {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void Enable(int id);
};

struct FpSpu {
    char pad[0xc0];
    int active;
    FpSpuOut *out;
    char pad2[0x4f8 - 0xc8];
    int flush;
    char pad3[0x54c - 0x4fc];
    int id;
};

int fp_spu_base_open(FpSpu *s, int a) __asm__("FUN_080e1140");
int fp_spu_base_close(FpSpu *s) __asm__("FUN_080e1180");
void fp_spu_base_flush(FpSpu *s) __asm__("FUN_080e11c0");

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

void fp_spu_flush(FpSpu *s) __asm__("FUN_08193120");
void fp_spu_flush(FpSpu *s)
{
    s->flush = 1;
    if (s->out)
        s->out->Enable(s->id);
    fp_spu_base_flush(s);
}
