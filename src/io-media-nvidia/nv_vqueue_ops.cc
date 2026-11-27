/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVqBuf {
    int x0;
    int x4;
    int x8;
    unsigned char *data;
    unsigned len;
};

struct NvVqSink {
    virtual int v0();
    virtual int v1();
    virtual int put(NvVqBuf *b);
    virtual int put_direct(NvVqBuf *b);
    virtual int flush();
    virtual int pause();
    virtual int stop();
};

struct NvVqListener {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int notify(int what, int arg);
};

struct NvVqHost {
    int x0;
    int x4;
    int x8;
    NvVqSink *sink;
};

struct NvVqTimer {
    char pad[24];
};

struct NvVqStream {
    char pad[0x1f0];
};

struct NvVqEvent {
    char pad[4];
};

struct NvVqInfo {
    int x0;
    NvVqTimer timer;
    char *name;
    int type;
    int pts;
    int state;
    int fourcc;
    int width;
    int height;
    float aspect;
    float rate;
};

struct NvVqSeq {
    int x0;
    int x4;
    int width;
    int height;
    int x16;
    char profile;
    char pad21[3];
    int f24;
    int f28;
    int f32;
    int f36;
    char level;
};

struct NvVqMsg {
    int x0;
    int x4;
    int x8;
    int flags;
    NvVqSeq *seq;
};

struct NvVqTime {
    int lo;
    int hi;
};

struct NvVqFmt {
    char level;
    char pad1[3];
    int fourcc;
    int x8;
    int width;
    int height;
    float aspect;
    float rate;
};

struct NvVqFmtReq {
    char pad[0x428];
    char profile;
    char pad429[3];
    int f8;
    int f12;
    int f16;
    int f20;
    NvVqFmt fmt;
};

struct NvVqState {
    int started;
    char profile;
    char pad5[3];
    int f8;
    int f12;
    int f16;
    int f20;
    char level;
    char pad25[3];
    int clock;
    int waiting;
    NvVqListener *listener;
    NvVqEvent ev;
};

struct NvVq {
    char pad[0x7c];
    NvVqHost host;
    NvVqStream stream;
    NvVqInfo info;
    NvVqState st;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_vq_stream_start(NvVqStream *s) __asm__("FUN_081a0980");
int nv_vq_stream_flush(NvVqStream *s) __asm__("FUN_081a0b40");

int nv_vq_restart(NvVq *q) __asm__("FUN_080e6bc0");
int nv_vq_restart(NvVq *q)
{
    int r = nv_vq_stream_start(&q->stream);
    if (NV_FAILED(r))
        return r;
    q->st.waiting = 0;
    q->info.pts = 0;
    return 0;
}

int nv_vq_flush_a(NvVq *q) __asm__("FUN_080e6c00");
int nv_vq_flush_a(NvVq *q)
{
    return nv_vq_stream_flush(&q->stream);
}

int nv_vq_flush_b(NvVq *q) __asm__("FUN_080e6c20");
int nv_vq_flush_b(NvVq *q)
{
    return nv_vq_stream_flush(&q->stream);
}

int nv_vq_set_time(NvVq *q, long long t, NvVqTime *out) __asm__("FUN_080e6c40");
int nv_vq_set_time(NvVq *q, long long t, NvVqTime *out)
{
    NvVqInfo *i = &q->info;
    if (i->type != 12) {
        if (t)
            return 0x8000000c;
        return 0;
    }
    NvVqState *s = &q->st;
    i->pts = (int)(t * s->clock / 720000 >> 11);
    *out = *(NvVqTime *)&t;
    s->waiting = 1;
    return 0;
}

int nv_vq_get_format(NvVq *q, NvVqFmtReq *r) __asm__("FUN_080e6ce0");
int nv_vq_get_format(NvVq *q, NvVqFmtReq *r)
{
    if (q->info.state != 1)
        return 1;
    r->fmt.fourcc = q->info.fourcc;
    r->fmt.width = q->info.width;
    r->fmt.height = q->info.height;
    r->fmt.aspect = q->info.aspect;
    r->fmt.rate = q->info.rate;
    if (q->info.type == 38) {
        r->profile = q->st.profile;
        r->f8 = q->st.f8;
        r->f12 = q->st.f12;
        r->f16 = q->st.f16;
        r->f20 = q->st.f20;
        r->fmt.level = q->st.level;
    }
    return 0;
}

int nv_vq_get_type(NvVq *q, int *type) __asm__("FUN_080e6d80");
int nv_vq_get_type(NvVq *q, int *type)
{
    if (q->info.state != 2)
        return 1;
    *type = q->info.type;
    return 0;
}

int nv_vq_ret0(NvVq *q) __asm__("FUN_080e6dc0");
int nv_vq_ret0(NvVq *q)
{
    return 0;
}
