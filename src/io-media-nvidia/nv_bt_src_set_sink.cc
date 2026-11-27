/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSink;

struct NvBtSrc {
    void *vt;
    char pad4[0x80];
    NvSink *sink;
};

int nv_bt_src_set_sink(NvBtSrc *s, NvSink *k) __asm__("FUN_080f5380");
int nv_bt_src_set_sink(NvBtSrc *s, NvSink *k)
{
    s->sink = k;
    return 0;
}
