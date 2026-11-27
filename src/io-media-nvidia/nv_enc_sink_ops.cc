/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSink {
    virtual int F0() = 0;
    virtual int F1() = 0;
    virtual int F2() = 0;
    virtual int F3() = 0;
};

struct NvCap {
    void *vt;
    char pad4[48];
    NvSink *sink;
};

int nvcap_f3b(NvCap *c) __asm__("FUN_080ced00");
int nvcap_f3b(NvCap *c)
{
    return c->sink->F3();
}

int nvcap_f2(NvCap *c) __asm__("FUN_080ced20");
int nvcap_f2(NvCap *c)
{
    return c->sink->F2();
}
