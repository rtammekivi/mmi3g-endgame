/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZN18CNvNetFileResponseC1Ev=0x082848e0 _ZN18CNvNetFileResponseD1Ev=0x08284940 _ZN18CNvNetFileResponse11DeserializeEP9INvBuffer=0x08284a20 _ZN22CNvNetFileWriteCommandC1Ev=0x08283fc0 _ZN22CNvNetFileWriteCommandD1Ev=0x08284000 _ZN22CNvNetFileWriteCommand9SerializeEP9INvBuffer=0x08284040 */

struct INvBuffer;

struct INvSerializer {
    virtual void s0() = 0;
};

struct ho_sb {
};

struct CNvBinarySerializer : INvSerializer, virtual ho_sb {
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

struct CNvNetFileWriteCommand : INvNetFilePacket {
    union {
        unsigned m_size;
    };
    CNvBinarySerializer m_ser;
    CNvNetFileWriteCommand();
    virtual ~CNvNetFileWriteCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct hw_dev {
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
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual int Send(const void *p, unsigned *n, int flags);
};

struct hw_cache {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int invalidate(int arg, int flag);
};

struct hw_conn {
    char x0[24];
    INvBuffer *buf;
    hw_dev *dev;
    char x32[52];
    int arg;
    char x88[12];
    hw_cache *cache;
};

int hw_conn_send(hw_conn *c) __asm__("FUN_08248800");
int hw_conn_recv(hw_conn *c) __asm__("FUN_082488a0");
int hw_conn_close(hw_conn *c) __asm__("FUN_082489a0");
int hw_conn_validate(hw_conn *c) __asm__("FUN_08248c60");

static inline int hw_ok(int r)
{
    int t = (unsigned)~r >> 31;
    __asm__ ("" : "+r" (t));
    return t;
}

static inline bool hw_failed(int r)
{
    return r < 0;
}

int hw_conn_write(hw_conn *const c, unsigned long long size, const void *data, unsigned long long *const written)
    __asm__("FUN_082484a0");
int hw_conn_write(hw_conn *const c, unsigned long long size, const void *data, unsigned long long *const written)
{
    *written = 0;
    int r = hw_conn_validate(c);
    bool f = hw_failed(r);
    if (__builtin_expect(f, 1))
        return r;
    CNvNetFileWriteCommand cmd;
    CNvNetFileResponse resp;
    unsigned n = size;
    cmd.m_size = n;
    cmd.Serialize(c->buf);
    f = hw_failed(hw_conn_send(c));
    if (f) {
        r = hw_conn_validate(c);
        f = hw_failed(r);
        if (f)
            return r;
        f = hw_failed(hw_conn_send(c));
        if (__builtin_expect(f, 0)) {
            hw_conn_close(c);
            c->cache->invalidate(c->arg, 1);
            return 0x8000004f;
        }
    }
    c->dev->Send(data, &n, 0);
    if (__builtin_expect(hw_conn_recv(c) < 0, 1)) {
        hw_conn_close(c);
        c->cache->invalidate(c->arg, 1);
        return 0x8000004f;
    }
    resp.Deserialize(c->buf);
    *written = hw_ok(resp.m_result) ? size : 0;
    return resp.m_result;
}
