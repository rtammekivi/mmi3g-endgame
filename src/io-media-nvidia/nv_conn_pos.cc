/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZN18CNvNetFileResponseC1Ev=0x082848e0 _ZN18CNvNetFileResponseD1Ev=0x08284940 _ZN18CNvNetFileResponse11DeserializeEP9INvBuffer=0x08284a20 _ZN20CNvNetFilePosCommandC1Ev=0x08284380 _ZN20CNvNetFilePosCommandD1Ev=0x082843c0 _ZN20CNvNetFilePosCommand9SerializeEP9INvBuffer=0x08284400 _ZN21CNvNetFileSizeCommandC1Ev=0x08284540 _ZN21CNvNetFileSizeCommandD1Ev=0x08284580 _ZN21CNvNetFileSizeCommand9SerializeEP9INvBuffer=0x082845c0 */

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

struct CNvNetFilePosCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFilePosCommand();
    virtual ~CNvNetFilePosCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileSizeCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFileSizeCommand();
    virtual ~CNvNetFileSizeCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct hf_conn {
    char x0[24];
    INvBuffer *buf;
    char x28[20];
    unsigned long long pos;
    unsigned long long size;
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

int hf_conn_pos(hf_conn *c, unsigned long long *const out) __asm__("FUN_08247bc0");
int hf_conn_pos(hf_conn *c, unsigned long long *const out)
{
    if (c->f72 && c->f64) {
        *out = c->pos;
        return 0;
    }
    int r = hf_conn_connect(c);
    bool f = hf_failed(r);
    if (f)
        return r;
    CNvNetFilePosCommand cmd;
    CNvNetFileResponse resp;
    cmd.Serialize(c->buf);
    r = hf_conn_call(c);
    f = hf_failed(r);
    if (__builtin_expect(f, 1))
        return r;
    resp.Deserialize(c->buf);
    *out = resp.m_value64;
    int s = resp.m_result;
    return s;
}

int hf_conn_size(hf_conn *c, unsigned long long *const out) __asm__("FUN_08247e00");
int hf_conn_size(hf_conn *c, unsigned long long *const out)
{
    if (c->f72 && c->f64) {
        *out = c->size;
        return 0;
    }
    int r = hf_conn_connect(c);
    bool f = hf_failed(r);
    if (f)
        return r;
    CNvNetFileSizeCommand cmd;
    CNvNetFileResponse resp;
    cmd.Serialize(c->buf);
    r = hf_conn_call(c);
    f = hf_failed(r);
    if (__builtin_expect(f, 1))
        return r;
    resp.Deserialize(c->buf);
    *out = resp.m_value64;
    int s = resp.m_result;
    return s;
}
