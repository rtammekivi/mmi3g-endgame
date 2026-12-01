/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZN18CNvNetFileResponseC1Ev=0x082848e0 _ZN18CNvNetFileResponseD1Ev=0x08284940 _ZN18CNvNetFileResponse11DeserializeEP9INvBuffer=0x08284a20 _ZN21CNvNetFileSeekCommandC1Ev=0x08284180 _ZN21CNvNetFileSeekCommandD1Ev=0x082841c0 _ZN21CNvNetFileSeekCommand9SerializeEP9INvBuffer=0x08284200 */

struct INvBuffer;

struct INvSerializer {
    virtual void s0() = 0;
};

struct CNvBinarySerializer : INvSerializer {
    virtual void s0();
};

struct INvNetFilePacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileResponse : INvNetFilePacket {
    int m_result;
    unsigned m_value;
    unsigned long long m_value64;
    CNvBinarySerializer m_ser;
    CNvNetFileResponse();
    virtual ~CNvNetFileResponse();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileSeekCommand : INvNetFilePacket {
    unsigned long long m_offset;
    unsigned m_whence;
    CNvBinarySerializer m_ser;
    CNvNetFileSeekCommand();
    virtual ~CNvNetFileSeekCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct hf_cache {
    unsigned avail;
    unsigned off;
    void Reset() throw() __asm__("FUN_08249fc0");
};

struct hf_conn {
    char x0[24];
    INvBuffer *buf;
    char x28[4];
    hf_cache cache;
    char x40[8];
    long long pos;
    long long size;
    int f64;
    int f68;
    int f72;
};

int hf_conn_call(hf_conn *c) __asm__("FUN_08247600");
int hf_conn_connect(hf_conn *c) __asm__("FUN_08248c60");

static inline bool hf_failed(int r)
{
    return r < 0;
}

int hf_conn_seek(hf_conn *const c, long long off, int whence) __asm__("FUN_082478c0");
int hf_conn_seek(hf_conn *const c, long long off, int whence)
{
    int r = hf_conn_connect(c);
    bool f = hf_failed(r);
    if (f)
        return r;
    CNvNetFileSeekCommand cmd;
    CNvNetFileResponse resp;
    resp.m_result = 0;
    long long old = c->pos;
    if (whence == 0)
        c->pos = off;
    else if (whence == 1)
        c->pos = c->size + off;
    else
        c->pos = old + off;
    bool send = false;
    if (c->f64 && c->f72) {
        int d = (int)c->pos - (int)old;
        unsigned a = d < 0 ? -d : d;
        if (old <= c->pos) {
            if (a < c->cache.avail) {
                c->cache.avail -= a;
                c->cache.off += a;
            } else {
                c->cache.Reset();
                send = true;
            }
        } else {
            if (c->cache.off >= a) {
                c->cache.off -= a;
                c->cache.avail += a;
            } else {
                c->cache.Reset();
                send = true;
            }
        }
    } else
        send = true;
    if (send) {
        cmd.m_offset = c->pos;
        cmd.m_whence = 0;
        cmd.Serialize(c->buf);
        int e = hf_conn_call(c);
        if (__builtin_expect(hf_failed(e), 1))
            return e;
        resp.Deserialize(c->buf);
    }
    int s = resp.m_result;
    return s;
}
