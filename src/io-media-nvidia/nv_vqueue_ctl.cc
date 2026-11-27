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
    int seq;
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

void nv_vq_ev_signal(NvVqEvent *e) __asm__("FUN_08165a80");

int nv_vq_stop(NvVq *q) __asm__("FUN_080e6f00");
int nv_vq_stop(NvVq *q)
{
    return q->host.sink->stop();
}

int nv_vq_flush(NvVq *q) __asm__("FUN_080e6f20");
int nv_vq_flush(NvVq *q)
{
    return q->host.sink->flush();
}

int nv_vq_pause(NvVq *q) __asm__("FUN_080e6f40");
int nv_vq_pause(NvVq *q)
{
    return q->host.sink->pause();
}

void nv_vq_nop(NvVq *q) __asm__("FUN_080e6f60");
void nv_vq_nop(NvVq *q)
{
}

int nv_vq_seq_header(NvVq *q, NvVqMsg *m) __asm__("FUN_080e6f80");
int nv_vq_seq_header(NvVq *q, NvVqMsg *m)
{
    if (q->st.started)
        return 1;
    if (!m->seq) {
        if (__builtin_expect(!(m->flags & 44), 1))
            return 0;
    } else {
        q->st.started = 1;
        NvVqSeq *h = (NvVqSeq *)m->seq;
        q->st.profile = h->profile;
        q->st.f8 = h->f24 != 0;
        q->st.f12 = h->f28 != 0;
        q->st.f16 = h->f32 != 0;
        q->st.f20 = h->f36 != 0;
        q->st.level = h->level;
        q->info.width = h->width << 4;
        q->info.height = h->height << 4;
        q->info.aspect = 0.0f;
        q->info.rate = 29.94f;
    }
    nv_vq_ev_signal(&q->st.ev);
    return 1;
}

int nv_vq_notify(NvVq *q, int *arg) __asm__("FUN_080e7060");
int nv_vq_notify(NvVq *q, int *arg)
{
    NvVqListener *l = q->st.listener;
    if (l)
        l->notify(4, *arg);
    return 0;
}
