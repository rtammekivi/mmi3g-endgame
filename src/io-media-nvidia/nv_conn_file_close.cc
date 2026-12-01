/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZN22CNvNetFileBasicCommandC2Ev=0x08283c40 _ZN22CNvNetFileBasicCommandD2Ev=0x08283c80 _ZN22CNvNetFileBasicCommand9SerializeEP9INvBuffer=0x08283ce0 _ZN18CNvNetFileResponseC1Ev=0x082848e0 _ZN18CNvNetFileResponseD1Ev=0x08284940 _ZN18CNvNetFileResponse11DeserializeEP9INvBuffer=0x08284a20 */
__asm__(".set _ZTV22CNvNetFileCloseCommand, 0x082c2128 - 8");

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

struct CNvNetFileBasicCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFileBasicCommand();
    virtual ~CNvNetFileBasicCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
};

struct CNvNetFileCloseCommand : CNvNetFileBasicCommand {
    virtual void key();
    int GetType();
    ~CNvNetFileCloseCommand() {}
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

struct hf_conn {
    char x0[24];
    INvBuffer *buf;
    int dev;
    char x32[44];
    int open;
};

int hf_conn_call(hf_conn *c) __asm__("FUN_08247600");

int hf_conn_close(hf_conn *c) __asm__("FUN_08249ca0");
int hf_conn_close(hf_conn *c)
{
    if (__builtin_expect(!c->open, 0))
        return 0x8000000a;
    c->open = 0;
    if (__builtin_expect(!c->dev, 0))
        return 0x8000004f;
    CNvNetFileCloseCommand cmd;
    CNvNetFileResponse resp;
    cmd.Serialize(c->buf);
    int e = hf_conn_call(c);
    if (__builtin_expect(e < 0, 1))
        return e;
    resp.Deserialize(c->buf);
    int s = resp.m_result;
    return s;
}

extern const char hf_cache_thread_name[] __asm__("s_082bf464");

const char *hf_cache_name() __asm__("FUN_08249ea0");
const char *hf_cache_name()
{
    return hf_cache_thread_name;
}
