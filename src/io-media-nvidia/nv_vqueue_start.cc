/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZNSs4_Rep11_S_terminalE=0x08380540 */
struct NvStr {
    struct Rep {
        static const char terminal __asm__("_ZNSs4_Rep11_S_terminalE");
        unsigned len;
        unsigned cap;
        int ref;
    };
    char *p;
    char *data() const { return p; }
    Rep *rep() const { return &((reinterpret_cast<Rep *>(data()))[-1]); }
    unsigned size() const { return rep()->len; }
    const char *c_str() const
    {
        unsigned n = size();
        data()[n] = Rep::terminal;
        return data();
    }
};

struct NvVqTimer {
    char pad[24];
};

struct NvVqStream {
    char pad[0x1f0];
};

struct NvVqInfo {
    int x0;
    NvVqTimer timer;
    NvStr name;
    int type;
    int pts;
};

struct NvVq {
    char pad[0x8c];
    NvVqStream stream;
    NvVqInfo info;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_vq_stream_start(NvVqStream *s) __asm__("FUN_081a0980");
int nv_vq_stream_config(NvVqStream *s, const char *name, int pts) __asm__("FUN_081a09e0");

int nv_vq_start(NvVq *q) __asm__("FUN_080e68e0");
int nv_vq_start(NvVq *q)
{
    int r = nv_vq_stream_start(&q->stream);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_vq_stream_config(&q->stream, q->info.name.c_str(), q->info.pts);
    if (NV_FAILED(r))
        return r;
    return 0;
}
