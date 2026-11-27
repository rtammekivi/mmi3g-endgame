/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSink {
    virtual int F0() = 0;
    virtual int F1() = 0;
    virtual int F2() = 0;
    virtual int F3() = 0;
    virtual void F4() = 0;
};

struct NvCap {
    void *vt;
    char pad4[48];
    NvSink *sink;
    char pad56[16];
    char enc[0xd0 - 72];
    int started;
};

int nv_enc_stop(void *enc) __asm__("FUN_080e0560");

void nvcap_stop(NvCap *c) __asm__("FUN_080cecc0");
void nvcap_stop(NvCap *c)
{
    c->sink->F4();
    if (c->started)
        nv_enc_stop(c->enc);
}
